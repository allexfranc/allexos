//=== C Libs ===
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
//=== TI Libs ===
#include "driverlib/rom_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
#include "inc/hw_memmap.h" // Defines base addresses for all peripherals like GPIO, UART, and timers.
#include "inc/hw_ints.h"
//=== allexOS Libs
#include "driver_motor_direction.h"

//=== Enable GPIO Output on PE1 and PE2 ===

void driver_motor_direction_init(){
    //
    // Enable Peripheral
    //
    MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    while(!MAP_SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE));

    MAP_GPIOPinTypeGPIOOutput(GPIO_PORTE_BASE, GPIO_PIN_1); // sets PE1 as an output pin.
    MAP_GPIOPinTypeGPIOOutput(GPIO_PORTE_BASE, GPIO_PIN_2); // sets PE2 as an output pin.
}


void driver_motor_direction_set_forward(void){
    MAP_GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_1, GPIO_PIN_1);
    MAP_GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_2, 0);

}

void driver_motor_direction_set_backward(void){
    MAP_GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_1, 0);
    MAP_GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_2, GPIO_PIN_2);
}
void driver_motor_direction_set_freewheel(void){
    MAP_GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_1, 0);
    MAP_GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_2, 0);
}

void driver_motor_direction_set_break(void){
    MAP_GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_1, GPIO_PIN_1);
    MAP_GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_2, GPIO_PIN_2);
}
