#include <stdint.h>
#include "inc/hw_memmap.h"
#include "driverlib/rom.h"
#include "uartstdio.h"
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
#define ADC_MAX         4073
#define ADC_MIN         12
#define ADC_MID         2008

#define DEADBAND_MID    50

static volatile uint16_t adc_last_read_value;
static semaphore_t semaphore_adc_done;
//
// This array is used for storing the data read from the ADC FIFO. It
// must be as large as the FIFO for the sequencer in use.  This example
// uses sequence 3 which has a FIFO depth of 1.  If another sequence
// was used with a deeper FIFO, then the array size must be changed.
//
static uint32_t pui32ADC0Value[1]; 

void ADCSeq3Handler(void){
    //
    // Clear the Interrupt Flag.
    //
    ROM_ADCIntClear(ADC0_BASE, 3);

    //
    // Read ADC Value.
    //
    ROM_ADCSequenceDataGet(ADC0_BASE, 3, pui32ADC0Value);

    if(semaphore_release_from_isr(&semaphore_adc_done) == 0){
		scheduler_set_PendSV_reset_countdown();
	}

}

void task_joystick_reader_init(void){
    semaphore_init(&semaphore_adc_done, SEM_BUSY, 1);
}

float get_normalized_adc(uint32_t raw){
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
        if(g_system_state.mode == SPORT){ //linear response
            normalized = normalized *  - 100.0f;
        }else if (g_system_state.mode == ECO){ // quadratic response
            normalized = normalized * normalized * - 100.0f;
        }
    } else{
        travel = neg_treshold - ADC_MIN;
        normalized = (neg_treshold - raw)/ travel ;
        if(g_system_state.mode == SPORT){
            normalized = normalized * 100.0f;
        }else if (g_system_state.mode == ECO){
            normalized = normalized * normalized * 100.0f;
        }
    }

    if(normalized > 99.0f) normalized = 100.0f;
    if(normalized < -99.0f) normalized = -100.0f;

    // Suponha que seu valor seja 75.43
    int32_t inteiro = (int32_t)normalized; // 75
    // Pega a parte decimal (75.43 - 75 = 0.43), multiplica por 100 = 43
    int32_t decimal = (int32_t)((normalized - (float)inteiro) * 100);

    // Se o valor for negativo, o decimal pode vir negativo (ex: -75.43 -> -0.43 * 100 = -43)
    if (decimal < 0) decimal = -decimal;

    //UARTprintf("NORM = %d.%02d\n", inteiro, decimal);

    return normalized;
}


void task_joystick_reader_entry(void) {

    while(1){
        //
        // Trigger the ADC conversion.
        //

        ROM_ADCProcessorTrigger(ADC0_BASE, 3);
        
        semaphore_acquire(&semaphore_adc_done);

        uint32_t adc_raw = pui32ADC0Value[0];

        UARTprintf("AIN0 = %4d\n", adc_raw);

        float adc_normalized = get_normalized_adc(adc_raw);

        g_system_state.throttle_input = adc_normalized;


        scheduler_task_sleep_ms(100);
    }

}