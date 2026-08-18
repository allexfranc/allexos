#include <stdbool.h>
#include "task_led.h"
#include "driver_led.h"
#include "scheduler.h"

void task_led_red(void){
    while(1){
        driver_leds_set_red_state(false);
        scheduler_task_sleep_ms(1000);
        driver_leds_set_red_state(true);
        scheduler_task_sleep_ms(1000);
        driver_leds_set_red_state(false);
        scheduler_task_sleep_ms(3000);
    }
}

void task_led_green(void){
    while(1){
        driver_leds_set_green_state(false);
        scheduler_task_sleep_ms(3000);
        driver_leds_set_green_state(true);
        scheduler_task_sleep_ms(1000);
        driver_leds_set_green_state(false);
        scheduler_task_sleep_ms(1000);
    }
}

void task_led_blue(void){
    while(1){
        driver_leds_set_blue_state(true);
        scheduler_task_sleep_ms(1000);
        driver_leds_set_blue_state(false);
        scheduler_task_sleep_ms(1000);
        driver_leds_set_blue_state(true);
        scheduler_task_sleep_ms(1000);
        driver_leds_set_blue_state(false);
        scheduler_task_sleep_ms(2000);
    }
}