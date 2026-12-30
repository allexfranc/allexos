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
//=== allexos Libs ===
#include "driver_board_button.h"
#include "nvic.h"

#define GPIOF_Handler_IRQ_NUMBER        30
#define GPIOF_NVIC_PRIORITY             2 // High Priority for motor on/off btn: TivaC has only 8 (0-7) priority levels!!!!

static void (*gpiof_callback_interrupt_ptr)(void) = NULL;

void GPIOF_Handler(void) {
    if(*gpiof_callback_interrupt_ptr != NULL){
        gpiof_callback_interrupt_ptr();
    }
}


//=== PF4 -> BOARD SW1 ===
void driver_board_button_init(void){
    //
    // Enable Peripheral
    //
    MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while(!MAP_SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF));

    MAP_GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_4); // sets PF4 as an input pin.

    //
    // enables a 2mA drive strength and activates the internal weak pull-up resistor (WPU), ensuring the pin stays HIGH when not pressed.
    //
    MAP_GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_4, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);


    //
    // Interrupt Config
    //
    MAP_GPIOIntDisable(GPIO_PORTF_BASE, GPIO_INT_PIN_4);                                // Disable interrupt during setup
    MAP_GPIOIntClear(GPIO_PORTF_BASE, GPIO_INT_PIN_4);                                  // Clear any pending interrupts
    MAP_GPIOIntTypeSet(GPIO_PORTF_BASE, GPIO_INT_PIN_4, GPIO_FALLING_EDGE);             // Falling edge trigger

    //
    // Set the NVIC priority using allexos kernel nvic functions
    //
    nvic_set_priority(GPIOF_Handler_IRQ_NUMBER, GPIOF_NVIC_PRIORITY);

    MAP_IntEnable(INT_GPIOF);

    MAP_GPIOIntEnable(GPIO_PORTF_BASE, GPIO_INT_PIN_4);                         // Enable interrupt for PF4
}

void driver_board_button_clear_interrupt(void){
    MAP_GPIOIntClear(GPIO_PORTF_BASE, GPIO_INT_PIN_4);
}

void driver_board_button_enable_interrupt(void){
    MAP_GPIOIntEnable(GPIO_PORTF_BASE, GPIO_INT_PIN_4);     // Enable interrupt for PF4
}

void driver_board_button_disable_interrupt(void){
    MAP_GPIOIntDisable(GPIO_PORTF_BASE, GPIO_INT_PIN_4);    // Disable interrupt during setup
}

void driver_board_button_register_interrupt_callback(void (*callback)(void)){
    gpiof_callback_interrupt_ptr = callback;
}
