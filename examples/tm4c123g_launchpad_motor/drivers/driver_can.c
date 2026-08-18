#include "driver_can.h"
#include <stdint.h>
#include <stdbool.h>
#include "driverlib/rom.h"
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/rom_map.h"
#include "driverlib/sysctl.h"
#include "inc/hw_can.h"
#include "driverlib/can.h"

tCANMsgObject sCANMessage;

void driver_can_init(void) {

    //
    // Enable the GPIO port that is used for the PWM output.
    //
    MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while(!MAP_SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB));


    //
    // Configure the GPIO pin muxing to select CAN0 functions for these pins.
    // This step selects which alternate function is available for these pins.
    // This is necessary if your part supports GPIO pin function muxing.
    // Consult the data sheet to see which functions are allocated per pin.
    // TODO: change this to select the port/pin you are using
    //
    MAP_GPIOPinConfigure(GPIO_PB4_CAN0RX);
    MAP_GPIOPinConfigure(GPIO_PB5_CAN0TX);


    //
    // Enable the alternate function on the GPIO pins.  The above step selects
    // which alternate function is available.  This step actually enables the
    // alternate function instead of GPIO for these pins.
    // TODO: change this to match the port/pin you are using
    //
    MAP_GPIOPinTypeCAN(GPIO_PORTB_BASE, GPIO_PIN_4 | GPIO_PIN_5);

    //
    // The GPIO port and pins have been set up for CAN.  The CAN peripheral
    // must be enabled.
    //
    MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_CAN0);
    while(!MAP_SysCtlPeripheralReady(SYSCTL_PERIPH_CAN0));

    //
    // Initialize the CAN controller
    //
    MAP_CANInit(CAN0_BASE);


     //
    // Set up the bit rate for the CAN bus.  This function sets up the CAN
    // bus timing for a nominal configuration.  You can achieve more control
    // over the CAN bus timing by using the function CANBitTimingSet() instead
    // of this one, if needed.
    // In this example, the CAN bus is set to 500 kHz.  In the function below,
    // the call to SysCtlClockGet() or ui32SysClock is used to determine the 
    // clock rate that is used for clocking the CAN peripheral.  This can be 
    // replaced with a  fixed value if you know the value of the system clock, 
    // saving the extra function call.  For some parts, the CAN peripheral is 
    // clocked by a fixed 8 MHz regardless of the system clock in which case 
    // the call to SysCtlClockGet() or ui32SysClock should be replaced with 
    // 8000000.  Consult the data sheet for more information about CAN 
    // peripheral clocking.
    //
    MAP_CANBitRateSet(CAN0_BASE, SysCtlClockGet(), 500000);

    //
    // Enable the CAN for operation.
    //
    MAP_CANEnable(CAN0_BASE);
}

void driver_can_send_status(uint32_t msg_id, uint8_t msg_length, uint8_t *msg_data){
    sCANMessage.ui32MsgID = msg_id; //arbitrary ID
    sCANMessage.ui32MsgIDMask = 0; //// Mask 0 for TX
    sCANMessage.ui32Flags = MSG_OBJ_NO_FLAGS;
    sCANMessage.ui32MsgLen = (uint32_t)msg_length; // the message is 4 bytes long
    sCANMessage.pui8MsgData = msg_data;

    //
    // Send the CAN message using object number 1 (not the same thing as
    // CAN ID, which is also 1 in this example).  This function will cause
    // the message to be transmitted right away.
    //
    MAP_CANMessageSet(CAN0_BASE, 1, &sCANMessage, MSG_OBJ_TYPE_TX);


}
