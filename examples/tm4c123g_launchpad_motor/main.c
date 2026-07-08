#include "allexos_api.h"
#include "driver_led.h"
#include "task_led.h"


int main(void){
    //---------------- allexos init ----------------//
    allexos_init();

    //---- clock dependent hardware initialization ---// -> document this!
    driver_init_leds();

    //-----tasks initialization----//
    /////////////////////////////////
    
    //-----tasks addition---------//
    allexos_add_task(task_led_red, 512, "LED RED", PRIORITY_MEDIUM);
    allexos_add_task(task_led_green, 512, "LED GREEN", PRIORITY_MEDIUM);
    allexos_add_task(task_led_blue, 512, "LED BLUE", PRIORITY_MEDIUM);
    
    //--------------- allexos start ---------------//
    allexos_start();

    //---------------------------------------------//
    while(1);
}