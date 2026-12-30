/* ALLEXOS */
#include "allexos_api.h"
/* DRIVERS */
#include "driver_dac.h"
#include "driver_uart.h"
#include "driver_led.h"
#include "driver_can.h"
/* TASKS */
#include "shared_objects.h"
#include "task_generator.h"
#include "task_led.h"

/*
USART3 PC10 (TX) PC11 (RX)
BOARD BUTTON PA0 - Change Wave
EXTERNAL BUTTON PA1 - Fine Coarse Mode
ADC PA2 - FREQ 
ADC PA3 - AMP
DAC PA4 - OUTPUT
LEDS - PD12, PD13, PD14, PD15
*/

/**/
int main(void) {
	
	//---------------- allexos init ----------------//
	allexos_init();
	//---- clock dependent hardware initialization ---// -> document this!
	driver_uart_init(115200);
	driver_led_init();
	driver_can_init(0x100);
	//-----tasks initialization----//
	//shared_objects_init();

	//-----tasks addition---------//
	//allexos_add_fast_task(task_led_orange, 512, "LED orange", PRIORITY_MEDIUM);
	//allexos_add_fast_task(task_led_blue, 512, "LED blue", PRIORITY_MEDIUM);
	//allexos_add_fast_task(task_led_green, 512, "LED green", PRIORITY_MEDIUM);

	//allexos_add_fast_task(task_generator_entry, 2048, "Generator", PRIORITY_HIGH);

	//--------------- allexos start ---------------//
	allexos_start();
	//---------------------------------------------//
    while(1);
}

void HardFault_Handler(void){

}
