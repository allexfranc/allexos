/* ALLEXOS */
#include "allexos_api.h"
/* DRIVERS */
#include "driver_adc.h"
#include "driver_button.h"
#include "driver_dac.h"
#include "driver_uart.h"
#include "driver_led.h"
#include "driver_display.h"
/* TASKS */
#include "shared_objects.h"
#include "task_input_reader.h"
#include "task_generator.h"
#include "task_led.h"
#include "task_display.h"
#include "task_monitor.h"
#include "task_stress_test.h"

/*DEBUG*/
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include "driver_led.h"
#include "board_config.h"

/*
USART3 PC10 (TX) PC11 (RX)
BOARD BUTTON PA0 - Change Wave
EXTERNAL BUTTON PA1 - Fine Coarse Mode
ADC PA2 - FREQ 
ADC PA3 - AMP
DAC PA4 - OUTPUT
LEDS - PD12, PD13, PD14, PD15
DISPLAY - PE4, PE5, PE7, PE8, PE9, PE10, PE11, PE12, PE13, PE14
*/

/**/
int main(void) {
	//----- blocking and clock independent hardware initialization -----// -> document this!
	driver_display_init();
	//---------------- allexos init ----------------//
	allexos_init();
	//---- clock dependent hardware initialization ---// -> document this!
	driver_uart_init(115200);
	driver_adc_init();
	driver_button_init();
    driver_dac_pipeline_init(AUDIO_SAMPLE_RATE);
	driver_led_init();
	//-----tasks initialization----//
	shared_objects_init();
	task_input_reader_init();
    //-----tasks addition---------//
	allexos_add_fast_task(task_led_orange, 512, "LED orange", PRIORITY_MEDIUM);
	allexos_add_fast_task(task_led_blue, 512, "LED blue", PRIORITY_MEDIUM);
	allexos_add_fast_task(task_led_green, 512, "LED green", PRIORITY_MEDIUM);
	allexos_add_fast_task(task_input_reader_entry, 2048, "Input Read", PRIORITY_MEDIUM);
	allexos_add_fast_task(task_generator_entry, 2048, "Generator", PRIORITY_HIGH);
	allexos_add_fast_task(task_display, 2048, "Display", PRIORITY_MEDIUM);
	allexos_add_fast_task(task_system_monitor, 2048, "Monitor", PRIORITY_MEDIUM);
	allexos_add_fast_task(task_stress_test_receiver, 1024, "Stress Receiver", PRIORITY_MEDIUM);
	allexos_add_fast_task(task_stress_test, 1024, "Stress Test", PRIORITY_LOW);
	//--------------- allexos start ---------------//
	allexos_start();
	//---------------------------------------------//
    while(1);
}

void HardFault_Handler(void){
	gpio_set(GPIOD, USER_LED_BLUE_PIN);
}
