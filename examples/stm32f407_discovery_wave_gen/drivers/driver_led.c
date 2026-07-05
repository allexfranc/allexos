#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include "driver_led.h"
#include "board_config.h"

void driver_led_init(void){
    rcc_periph_clock_enable(RCC_GPIOD);
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, USER_LED_GREEN_PIN);
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, USER_LED_ORANGE_PIN);
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, USER_LED_RED_PIN);
    gpio_mode_setup(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, USER_LED_BLUE_PIN);
}

void driver_led_set_red(void){
	gpio_set(GPIOD, USER_LED_RED_PIN);
}

void driver_led_clear_red(void){    
    gpio_clear(GPIOD, USER_LED_RED_PIN);
}