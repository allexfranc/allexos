#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/exti.h>
#include <libopencm3/cm3/nvic.h>
#include "driver_button.h"

#define BUTTON_IRQ_PRIORITY         9

static void board_button_init(void){
    
    rcc_periph_clock_enable(RCC_GPIOA);

    rcc_periph_clock_enable(RCC_SYSCFG);

    gpio_mode_setup(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO0);

    exti_select_source(EXTI0, GPIOA);

    exti_set_trigger(EXTI0, EXTI_TRIGGER_RISING);

    exti_enable_request(EXTI0);

    nvic_enable_irq(NVIC_EXTI0_IRQ);
    nvic_set_priority(NVIC_EXTI0_IRQ, BUTTON_IRQ_PRIORITY);
}

static void external_button1_init(void){

    rcc_periph_clock_enable(RCC_GPIOA);

    rcc_periph_clock_enable(RCC_SYSCFG);

    gpio_mode_setup(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, GPIO1);

    exti_select_source(EXTI1, GPIOA);

    exti_set_trigger(EXTI1, EXTI_TRIGGER_FALLING);

    exti_enable_request(EXTI1);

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
