#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/exti.h>
#include <libopencm3/cm3/nvic.h>
#include "driver_button.h"

#define BUTTON_IRQ_PRIORITY         9

static void board_button_init(void){
	 // 1. Habilitar clocks necessários
    // Clock para a porta A (onde está o pino PA0)
    rcc_periph_clock_enable(RCC_GPIOA);
    // Clock para o controlador SYSCFG (necessário para mapear o EXTI)
    rcc_periph_clock_enable(RCC_SYSCFG);

    // 2. Configurar o pino do botão (PA0) Pull down externo no botao!
    gpio_mode_setup(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO0);

    // 3. Configurar o EXTI (External Interrupt Controller)
    // Mapeia a linha EXTI0 para a Porta A
    exti_select_source(EXTI0, GPIOA);
    // Define o gatilho da interrupção para borda de descida (quando o botão é pressionado)
    exti_set_trigger(EXTI0, EXTI_TRIGGER_RISING);
    // Habilita a requisição de interrupção na linha EXTI0
    exti_enable_request(EXTI0);

    // 4. Habilitar a interrupção no NVIC (Nested Vector Interrupt Controller)
    nvic_enable_irq(NVIC_EXTI0_IRQ);
    nvic_set_priority(NVIC_EXTI0_IRQ, BUTTON_IRQ_PRIORITY);
}

static void external_button1_init(void){
	 // 1. Habilitar clocks necessários
    // Clock para a porta A
    rcc_periph_clock_enable(RCC_GPIOA);
    // Clock para o controlador SYSCFG (necessário para mapear o EXTI)
    rcc_periph_clock_enable(RCC_SYSCFG);

    // 2. Configurar o pino do botão (PA1) Pull down externo no botao!
    gpio_mode_setup(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, GPIO1);

    // 3. Configurar o EXTI (External Interrupt Controller)
    // Mapeia a linha EXTI1 para a Porta A
    exti_select_source(EXTI1, GPIOA);
    // Define o gatilho da interrupção para borda de descida (quando o botão é pressionado)
    exti_set_trigger(EXTI1, EXTI_TRIGGER_FALLING);
    // Habilita a requisição de interrupção na linha EXTI1
    exti_enable_request(EXTI1);

    // 4. Habilitar a interrupção no NVIC (Nested Vector Interrupt Controller)
    nvic_enable_irq(NVIC_EXTI1_IRQ);
    nvic_set_priority(NVIC_EXTI1_IRQ, BUTTON_IRQ_PRIORITY);
}

void driver_button_init(){
    board_button_init();
    external_button1_init();
}

void driver_enable_exti0_request(void)
{
	exti_enable_request(EXTI0);
}

void driver_disable_exti0_request(void)
{
	exti_disable_request(EXTI0);
}

void driver_enable_exti1_request(void)
{
	exti_enable_request(EXTI1);
}

void driver_disable_exti1_request(void)
{
	exti_disable_request(EXTI1);
}

void driver_reset_ext0_request(void)
{
	exti_reset_request(EXTI0);
}

void driver_reset_ext1_request(void)
{
	exti_reset_request(EXTI1);
}
