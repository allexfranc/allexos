#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/adc.h"
#include "driverlib/interrupt.h"
#include "driverlib/rom.h"

#include "driver_adc.h"
#include "nvic.h"

/*
// Position 17 on the Peripheral Interrupts (IRQs) part of the vector table 
// vector table  = Core Interrupts + Peripheral Interrupts
*/
#define ADCSeq3Handler_IRQ_NUMBER   17
#define ADC_PRIORITY                4 // TivaC has only 8 (0-7) priority levels!!!!

void driver_adc_init(void){
    //
    // Enable the peripherals used by this driver.
    //
    ROM_SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    ROM_SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);

    //
    // Enable the GPIO pin for ADC0 Channel 3 (PE0) which configures it for
    // analog functionality.
    //
    ROM_GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_0);

    //
    // Disable the ADC0 sequence 3 interrupt on the processor (NVIC).
    //
    ROM_IntDisable(INT_ADC0SS3);

    //
    // Disable interrupts for ADC0 sample sequence 3 to configure it.
    //
    ROM_ADCIntDisable(ADC0_BASE, 3);

    //
    // Disable ADC0 sample sequence 3.  With the sequence disabled, it is now
    // safe to load the new configuration parameters.
    //
    ROM_ADCSequenceDisable(ADC0_BASE, 3);

    //
    // Enable sample sequence 3 with a processor signal trigger.  Sequence 3
    // will do a single sample when the processor sends a signal to start the
    // conversion.  Each ADC module has 4 programmable sequences, sequence 0
    // to sequence 3.  This example is arbitrarily using sequence 3.
    //
    ROM_ADCSequenceConfigure(ADC0_BASE, 3, ADC_TRIGGER_PROCESSOR, 0);

    //  
    // Configure step 0 on sequence 3.  Sample channel 0 (ADC_CTL_CH0) in
    // single-ended mode (default) and configure the interrupt flag
    // (ADC_CTL_IE) to be set when the sample is done.  Tell the ADC logic
    // that this is the last conversion on sequence 3 (ADC_CTL_END).  Sequence
    // 3 has only one programmable step.  Sequence 1 and 2 have 4 steps, and
    // sequence 0 has 8 programmable steps.  Since we are only doing a single
    // conversion using sequence 3 we will only configure step 0.  For more
    // information on the ADC sequences and steps, reference the datasheet.
    //
    ROM_ADCSequenceStepConfigure(ADC0_BASE, 3, 0, ADC_CTL_CH3 | ADC_CTL_IE |
                             ADC_CTL_END);

    //
    // Activate Hardware OverSampling: take 64 samples, divide by 64 and return the average
    //
    ROM_ADCHardwareOversampleConfigure(ADC0_BASE, 64);

    //
    // Since sample sequence 3 is now configured, it must be enabled.
    //
    ROM_ADCSequenceEnable(ADC0_BASE, 3);

    //
    // Clear the interrupt status flag.  This is done to make sure the
    // interrupt flag is cleared before we sample.
    //
    ROM_ADCIntClear(ADC0_BASE, 3);

    //
    // Enable the ADC 0 sample sequence 3 interrupt.
    //
    ROM_ADCIntEnable(ADC0_BASE, 3);

    //
    // Set the NVIC priority using allexos kernel nvic functions
    //
    nvic_set_priority(ADCSeq3Handler_IRQ_NUMBER, ADC_PRIORITY);

    //
    // Enable the interrupt for ADC0 sequence 3 on the processor (NVIC).
    //
    ROM_IntEnable(INT_ADC0SS3);
}