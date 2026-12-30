#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/stm32/can.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/nvic.h>


#include "driver_can.h"

//DEBUG
#include "driver_led.h"
#include "board_config.h"


#define IRQ_CAN1_RX0_PRIORITY   4
#define TOTAL_QUANTA            14
#define BAUD_RATE               500000


// aplicar essa formula:
// BaudRate * Total_TQ * Prescaler = rcc_apb1_frequency

// === PD0 - RX, PD1 - TX

void driver_can_init(uint32_t target_id) {
    // 1. Liga os Clocks do GPIO e da CAN1
    rcc_periph_clock_enable(RCC_GPIOD);
    rcc_periph_clock_enable(RCC_CAN1);

    // 2. Configura os pinos PD0 e PD1 para Função Alternativa (AF9 = CAN)
    gpio_mode_setup(GPIOD, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO0 | GPIO1);
    gpio_set_af(GPIOD, GPIO_AF9, GPIO0 | GPIO1);

    // 3. Inicializa a CAN1 (Baudrate de 500 kbps)
    // Assumindo que a placa está com o clock padrão, esses são os tempos mágicos do bxCAN
    //

    // aplicar essa formula:
    // BaudRate * Total_TQ * Prescaler = rcc_apb1_frequency

    uint8_t can_prescaler = rcc_apb1_frequency / (TOTAL_QUANTA * BAUD_RATE);

    can_init(CAN1,
             false,           // TTCM (Time Triggered)
             true,            // ABOM (Auto Bus-Off Management - Importante!)
             false,           // AWUM (Auto Wake-Up)
             false,           // NART (No Auto-Retransmission)
             false,           // RFLM (Receive FIFO Locked Mode)
             false,           // TXFP (Transmit FIFO Priority)
             CAN_BTR_SJW_1TQ, // Resync Jump Width
             CAN_BTR_TS1_9TQ, // Time Segment 1
             CAN_BTR_TS2_4TQ, // Time Segment 2
             can_prescaler,   // Prescaler (Ajuste conforme o clock real da sua placa para dar 500k)
             false,           // Loopback desativado
             false);          // Silent mode desativado

    // 4. Configura o Banco de Filtros nº 0
    // O grande segredo da STM32: IDs padrão (11 bits) precisam ser deslocados (shifted) 21 bits pra esquerda!
    uint32_t id = (target_id << 21);
    uint32_t mask = (0x7FF << 21); // 0x7FF é 11 bits em '1' (Exige que o ID seja EXATAMENTE 0x100)

    can_filter_id_mask_32bit_init( 
        0,       // Filtro número 0
        id, // O que estamos procurando
        mask, // A máscara
        0,       // Direcionar para a FIFO 0!
        true     // Habilitar o filtro
    );

    // 5. Habilita a interrupção para quando algo chegar na FIFO 0
    can_enable_irq(CAN1, CAN_IER_FMPIE0);

    // 6. Enable NVIC interrupts
    nvic_enable_irq(NVIC_CAN1_RX0_IRQ);
    nvic_set_priority(NVIC_CAN1_RX0_IRQ, IRQ_CAN1_RX0_PRIORITY);

}

typedef struct __attribute__((packed)) {
    uint16_t rpm;
    bool is_motor_on;
} can_audio_payload_t; // maked the compiler not use byte padding, guaranteeing 3 bytes.


void CAN1_RX0_IRQHandler(void){
    uint32_t id;
    bool ext, rtr;
    uint8_t fmi;
    uint8_t length;
    uint8_t data[8]; // O array de bytes cru que vem do barramento
    uint16_t timestamp;

    if (CAN_RF0R(CAN1) & CAN_RF0R_FMP0_MASK) {
        
        // 2. Lê a mensagem. Isso "Puxa" a mensagem da fila e limpa a interrupção automaticamente.
        can_receive(CAN1, 0, false, &id, &ext, &rtr, &fmi, &length, data, &timestamp);

        // 3. Verifica se é exatamente quem a gente quer (apenas por segurança)
        if (id == 0x100) {
            
            // 4. O TRUQUE DE MÁGICA INVERSO!
            // Criamos um ponteiro do tipo da nossa struct, apontando para o array de dados cru
            can_audio_payload_t *payload = (can_audio_payload_t *)data;

            // 5. Copia os valores para a sua variável do RTOS usar livremente

            if(payload->rpm > 250.0f){
                gpio_set(GPIOD, USER_LED_ORANGE_PIN);
            }else{
                gpio_set(GPIOD, USER_LED_BLUE_PIN);
            }


            if(payload->is_motor_on){
                gpio_set(GPIOD, USER_LED_GREEN_PIN);
            }
            else{
                gpio_set(GPIOD, USER_LED_RED_PIN);
            }

        }
    }
}