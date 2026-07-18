#include "allexos_api.h"
#include "driver_led.h"
#include "driver_uart.h"
#include "task_led.h"
#include "driver_adc.h"
#include "task_joystick_reader.h"
#include "uartstdio.h"
#include "shared_objects.h"


int main(void){
    //---------------- allexos init ----------------//
    allexos_init();

    //---- clock dependent hardware initialization ---// -> document this!
    driver_init_uart(115200);
    driver_init_leds();
    driver_adc_init();

    //-----tasks initialization----//
    /////////////////////////////////
    task_joystick_reader_init();
    shared_objects_init();
    UARTprintf("INIT \n");

    //-----tasks addition---------//
    allexos_add_task(task_led_red, 512, "LED RED", PRIORITY_MEDIUM);
    allexos_add_task(task_led_green, 512, "LED GREEN", PRIORITY_MEDIUM);
    allexos_add_task(task_led_blue, 512, "LED BLUE", PRIORITY_MEDIUM);
    allexos_add_task(task_joystick_reader_entry, 1024, "JOYSTICK", PRIORITY_MEDIUM);
    UARTprintf("START \n");
    //--------------- allexos start ---------------//
    allexos_start();

    //---------------------------------------------//
    while(1);
}