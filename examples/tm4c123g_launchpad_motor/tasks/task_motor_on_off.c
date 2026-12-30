//=== C Libs ===
#include <stdbool.h>
#include <stddef.h>
//=== DRIVERS  ===
#include "driver_led.h"
#include "driver_board_button.h"
//=== allexOS Libs ===
#include "shared_objects.h"
#include "scheduler.h"
#include "timer.h"

static volatile bool motor_start_button_pressed = false;
static timer_t timer_btn_debounce;

void debouncer_motor_on_off_btn(void){
    driver_board_button_clear_interrupt();
    driver_board_button_enable_interrupt();     // Enable interrupt for PF4
}

void btn_interrupt_handler(void) {
    driver_board_button_disable_interrupt();                // Disable interrupt during setup
    driver_board_button_clear_interrupt();                  // Clear interrupt flag
    motor_start_button_pressed = true;                     // Set flag to notify main loop
}

static void motor_on(void){
    driver_leds_set_red_state(false);
    driver_leds_set_green_state(true);
}

static void motor_off(void){
    driver_leds_set_green_state(false);
    driver_leds_set_red_state(true);
}

void task_motor_on_off_init(void){
    timer_init(&timer_btn_debounce, 500, (timer_callback_t)debouncer_motor_on_off_btn, NULL, 0);
    driver_board_button_register_interrupt_callback(btn_interrupt_handler);
    mutex_lock(&g_mtx_system_state);
    g_system_state.is_motor_on = false;
    motor_off();
    mutex_unlock(&g_mtx_system_state);
}

void task_motor_on_off_entry(void){
    while(1) {

        if(motor_start_button_pressed){
            motor_start_button_pressed = false;
            timer_start(&timer_btn_debounce);
            if(g_system_state.is_motor_on){
                mutex_lock(&g_mtx_system_state);
                g_system_state.is_motor_on = false;
                mutex_unlock(&g_mtx_system_state);
                motor_off();
            }
            else{
                mutex_lock(&g_mtx_system_state);
                g_system_state.is_motor_on = true;
                mutex_unlock(&g_mtx_system_state);
                motor_on();
            }
        }

        scheduler_task_sleep_ms(50);
    }
}

