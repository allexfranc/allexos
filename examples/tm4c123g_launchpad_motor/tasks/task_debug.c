//=== C Libs ===
#include <stdint.h>
#include <stdbool.h>
//=== DRIVERS ===
#include "uartstdio.h"
//=== allexOS Libs ===
#include "scheduler.h"
#include "shared_objects.h"
#include "mutex.h"
#include "task_debug.h"

void task_debug_entry(void){
    while (1) {
        mutex_lock(&g_mtx_system_state);
        bool is_on = g_system_state.is_motor_on;
        uint8_t mode = (uint8_t)g_system_state.mode;
        uint16_t rpm = g_system_state.rpm;
        int dir = g_system_state.direction;
        float thottle = g_system_state.throttle_input;
        mutex_unlock(&g_mtx_system_state);

        UARTprintf("ON: %d\n", is_on);
        UARTprintf("Mode: %d\n", mode);
        UARTprintf("RPM: %d\n", rpm);
        UARTprintf("Direction: %d\n", dir);
        UARTprintf("Throttle: %d\n", (int)(thottle*100));

        scheduler_task_sleep_ms(1000);
    }
    
}