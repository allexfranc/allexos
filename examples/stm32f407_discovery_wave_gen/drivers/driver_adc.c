#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/exti.h>
#include <libopencm3/stm32/adc.h>
#include <libopencm3/cm3/nvic.h>
#include "driver_adc.h"

#define ADC_IRQ_PRIORITY            10

void driver_adc_init(void) {
    // 1. Enable clocks
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_ADC1);

    // 2. Setup PA2 and PA3 as analog input
    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO2 | GPIO3);

    // 3. Turn ADC off for setup
    adc_power_off(ADC1);

    // 4. Configurar o prescaler do clock do ADC (clock comum a todos os ADCs)
    adc_set_clk_prescale(ADC_CCR_ADCPRE_BY4);

    // 5. Configurar parâmetros específicos do ADC1
    adc_set_single_conversion_mode(ADC1);
    adc_set_resolution(ADC1, ADC_CR1_RES_12BIT); // Constante correta
    adc_set_right_aligned(ADC1);
    // wait 480 clock cycles before converting the read value
    adc_set_sample_time_on_all_channels(ADC1, ADC_SMPR_SMP_480CYC);

    // 6. Habilitar a interrupção de Fim de Conversão no periférico ADC
    adc_enable_eoc_interrupt(ADC1);

    // 7. Habilitar a IRQ no NVIC
    nvic_enable_irq(NVIC_ADC_IRQ);

    // 8. Definir a prioridade da IRQ no NVIC
    nvic_set_priority(NVIC_ADC_IRQ, ADC_IRQ_PRIORITY);

    // 9. Ligar o ADC
    adc_power_on(ADC1);
}

uint32_t driver_adc_read_regular(){
    return adc_read_regular(ADC1);
}

void driver_adc_set_regular_sequence(uint8_t length, uint8_t channel[]){
    adc_set_regular_sequence(ADC1, length, channel);
}

void driver_adc_start_conversion_regular(){
    adc_start_conversion_regular(ADC1);
}


