//=== C Libs ===
#include <stdint.h>
//=== DRIVERS/TI Libs ===
#include "driver_pwm.h"
#include "driver_motor_direction.h"
#include "uartstdio.h"
//=== allexOS Libs ===
#include "task_motor_output.h"
#include "shared_objects.h"
#include "scheduler.h"
#include "mutex.h"

#define MOTOR_BASELINE          0.15f
#define INERTIA_STEP_SIM        0.02f

static float current_dc = 0.0f;

void task_motor_output_entry(void){

    while(1){

        mutex_lock(&g_mtx_system_state);
        bool motor_on = g_system_state.is_motor_on;
        float raw_input = g_system_state.throttle_input;
        mutex_unlock(&g_mtx_system_state);        

        //UARTprintf("raw: %d\n", (int)(raw_input*100));

        if(motor_on){
            // motor ON
            float target_dc = 0.0f;
            if(raw_input >= 0.0f){ // RAW is POSITIVE!
                target_dc = MOTOR_BASELINE + raw_input * (1.0f - MOTOR_BASELINE);
            } else{ // RAW is NEGATIVE!
                target_dc = raw_input;
            }

            float diff = target_dc - current_dc;
            
            if(diff >= INERTIA_STEP_SIM) {
                current_dc += INERTIA_STEP_SIM;
            } 
            else if(diff <= -INERTIA_STEP_SIM) {
                current_dc -= INERTIA_STEP_SIM;     
            } 
            else {
                current_dc = target_dc;
            }


            //UARTprintf("current_dc: %d\n", (int)(current_dc*100));

            if(current_dc >= INERTIA_STEP_SIM/2){
                driver_motor_direction_set_forward();
                driver_pwm_set_duty_cycle(current_dc);
            } else if (current_dc <= -INERTIA_STEP_SIM/2){
                driver_motor_direction_set_backward();
                driver_pwm_set_duty_cycle(-1.0f * current_dc);
            }else{
                driver_motor_direction_set_freewheel();
                driver_pwm_set_duty_cycle(0.0f);
            }
        
        
        } else { 
            // motor OFF
            current_dc = 0.0f;
            driver_pwm_set_duty_cycle(0.0f);
            driver_motor_direction_set_freewheel();
        }

        scheduler_task_sleep_ms(50);
    }

}