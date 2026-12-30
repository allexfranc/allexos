//=== C Libs ===
#include <stdint.h>
//=== DRIVERS ===
#include "driver_qei.h"
#include "uartstdio.h"
//=== allexOS Libs ===
#include "task_motor_rpm.h"
#include "scheduler.h"
#include "shared_objects.h"
#include "mutex.h"

static uint16_t smoothed_rpm = 0;

void task_motor_rpm_entry(void) {
    while (1){
        uint16_t rpm = driver_qei_get_rpm();
        int direction = driver_qei_get_direction();

        if (smoothed_rpm !=0) {
            smoothed_rpm = (rpm + smoothed_rpm*3)/4;
        }else{
            smoothed_rpm = rpm;
        }
        
        mutex_lock(&g_mtx_system_state);
        g_system_state.rpm = smoothed_rpm;
        g_system_state.direction = direction;
        mutex_unlock(&g_mtx_system_state);
        scheduler_task_sleep_ms(50);
    }
}