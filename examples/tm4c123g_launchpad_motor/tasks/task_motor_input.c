//=== C libs ===
#include <stdint.h>
//=== DRIVERS/TI Libs ===
#include "driver_adc.h"
//=== allexOS Libs ===
#include "semaphore.h"
#include "scheduler.h"
#include "shared_objects.h"

/*
=== HARDWARE INFO ===
    (Considering the pcb inlays as reference for up/down)
    Joystick goes forward ->    MIN_VALUE
    Joystick goes backward ->   MAX_VALUE
*/

/*
=== Measured values ===
 */
#define ADC_MAX         4057
#define ADC_MIN         1
#define ADC_MID         2029

#define DEADBAND_MID    50

static volatile uint16_t adc_last_read_value;
static semaphore_t semaphore_adc_done;
//
// This array is used for storing the data read from the ADC FIFO. It
// must be as large as the FIFO for the sequencer in use.  This example
// uses sequence 3 which has a FIFO depth of 1.  If another sequence
// was used with a deeper FIFO, then the array size must be changed.
//
static uint32_t raw_adc_buffer[1]; 


void adc_seq3_handler(void){
    //
    // Clear the Interrupt Flag.
    //
    driver_adc_interrupt_clear();
    //
    // Read ADC Value.
    //
    driver_adc_get_raw_value(raw_adc_buffer);

    if(semaphore_release_from_isr(&semaphore_adc_done) == 0){
		scheduler_set_PendSV_reset_countdown();
	}

}

void task_motor_input_init(void){
    driver_adc_register_interrupt_callback(adc_seq3_handler);
    semaphore_init(&semaphore_adc_done, SEM_BUSY, 1);
}

float get_normalized_adc(uint32_t raw, driver_mode_t driver_mode){
    

    if(raw > ADC_MAX) raw = ADC_MAX;
    if(raw < ADC_MIN) raw = ADC_MIN;

    float normalized = 0.0f;
    float travel = 1.0f;
    uint16_t pos_treshold = ADC_MID + DEADBAND_MID;
    uint16_t neg_treshold = ADC_MID - DEADBAND_MID;


    if(raw >= neg_treshold && raw <= pos_treshold){
        return 0.0f;
    }

    if(raw > ADC_MID){
        travel = ADC_MAX - pos_treshold;
        normalized = (raw - pos_treshold)/ travel ;
        if(driver_mode == SPORT){ //linear response
            normalized = normalized *  - 1.0f;
        }else if (driver_mode == ECO){ // quadratic response
            normalized = normalized * normalized * - 1.0f;
        }
    } else{
        travel = neg_treshold - ADC_MIN;
        normalized = (neg_treshold - raw)/ travel ;
        if(driver_mode == SPORT){
            normalized = normalized;
        }else if (driver_mode == ECO){
            normalized = normalized * normalized;
        }
    }

    if(normalized > 0.99f) normalized = 1.0f;
    if(normalized < -0.99f) normalized = -1.0f;

    return normalized;
}


void task_motor_input_entry(void) {

    while(1){
        //
        // Trigger the ADC conversion.
        //

        driver_adc_trigger_conversion();
        
        semaphore_acquire(&semaphore_adc_done);

        uint32_t adc_raw = raw_adc_buffer[0];

        mutex_lock(&g_mtx_system_state);
        driver_mode_t driver_mode = g_system_state.mode;
        mutex_unlock(&g_mtx_system_state);

        float adc_normalized = get_normalized_adc(adc_raw, driver_mode);

        mutex_lock(&g_mtx_system_state);
        g_system_state.throttle_input = adc_normalized;
        mutex_unlock(&g_mtx_system_state);

        scheduler_task_sleep_ms(50);
    }

}