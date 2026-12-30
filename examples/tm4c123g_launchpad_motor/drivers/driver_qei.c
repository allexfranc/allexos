//=== C Libs ===
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
//=== TI Libs ===
#include "driverlib/rom_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/interrupt.h"
#include "inc/hw_memmap.h" // Defines base addresses for all peripherals like GPIO, UART, and timers.
#include "inc/hw_ints.h"
#include "driverlib/qei.h"
//=== allexOS Libs ===
#include "driver_qei.h"

#define TARGET_SAMPLE_RATE              20 // Measure the encoder twenty times per sec
#define ENCODER_TICKS_PER_TURN          11
#define COUNT_BOTH_EDGES_BOTH_CHANNELS  4
#define REDUCTION_GEAR_RATIO            9.68f

//=== PC5, PC6 -> QEI1
void driver_qei_init(void){

    //1 - Turn on the module
    MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);
    while(!MAP_SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOC));

    //1.1 - The QEI1 peripheral must be enabled for use.
    //
    MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_QEI1);
    while(!MAP_SysCtlPeripheralReady(SYSCTL_PERIPH_QEI1));

    // 2 - multiplexing: QEI is a digital function, so it must be routed!
    MAP_GPIOPinConfigure(GPIO_PC5_PHA1);
    MAP_GPIOPinConfigure(GPIO_PC6_PHB1);

    // 2.1 - now this pin is part of the qei module
    MAP_GPIOPinTypeQEI(GPIO_PORTC_BASE, GPIO_PIN_5);
    MAP_GPIOPinTypeQEI(GPIO_PORTC_BASE, GPIO_PIN_6);


    //
    // QEI_CONFIG_CAPTURE_A_B: count both falling and rising edges
    // QEI_CONFIG_NO_RESET: some encoders have a pulse to zero the encoder at each complete rev
    // QEI_CONFIG_QUADRATURE: confirm the pulses are 90 degress phased
    // QEI_CONFIG_NO_SWAP: swap channels, I say the direction is apposite to what the encoder set as forward
    // 0xFFFFFFFF: two's compliment when the count overflows. last value: BIG_VALUE, new value: SMALL_NUMBER. SMALL_VALUE - BIG_VALUE = 2s compliment
    MAP_QEIConfigure(QEI1_BASE, (QEI_CONFIG_CAPTURE_A_B | QEI_CONFIG_NO_RESET |
            QEI_CONFIG_QUADRATURE | QEI_CONFIG_SWAP), 0xFFFFFFFF);


    uint32_t clk_count = MAP_SysCtlClockGet()/TARGET_SAMPLE_RATE;
    MAP_QEIVelocityConfigure(QEI1_BASE, QEI_VELDIV_1, clk_count);

    MAP_QEIFilterConfigure(QEI1_BASE, QEI_FILTCNT_17);
    MAP_QEIFilterEnable(QEI1_BASE);
    //
    // Enable the QEI1 block
    //
    MAP_QEIVelocityEnable(QEI1_BASE);
    MAP_QEIEnable(QEI1_BASE);


}

//the motor gives 11 signals per rpm, since we configured QEI_CONFIG_CAPTURE_A_B, thats
// rising and falling edges on both channels. so 44 counts per turn.
uint16_t driver_qei_get_rpm(void){
    uint32_t counts_per_interval = MAP_QEIVelocityGet(QEI1_BASE);
    uint16_t counts_per_rev = ENCODER_TICKS_PER_TURN * COUNT_BOTH_EDGES_BOTH_CHANNELS * REDUCTION_GEAR_RATIO;
    uint16_t rpm = ((counts_per_interval * TARGET_SAMPLE_RATE) * 60) / counts_per_rev;
    return rpm;
}

int driver_qei_get_direction(void){
    return MAP_QEIDirectionGet(QEI1_BASE);
}
