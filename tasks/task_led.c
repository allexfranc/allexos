#include "task_led.h"
#include "syscall.h"
#include <stdint.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include "board_config.h"

void task_led_orange(void)
{
    while(1){
        gpio_toggle(GPIOD, USER_LED_ORANGE_PIN);
        scheduler_task_sleep_ms(1000);
    }
}
void task_led_blue(void)
{
    while(1){
        gpio_toggle(GPIOD, USER_LED_BLUE_PIN);
        scheduler_task_sleep_ms(1000);
    }
}

void task_led_green(void)
{
    while(1){
        gpio_toggle(GPIOD, USER_LED_GREEN_PIN);
        scheduler_task_sleep_ms(500);
    }
}
