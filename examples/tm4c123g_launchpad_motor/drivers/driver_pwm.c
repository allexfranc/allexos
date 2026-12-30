#include <stdint.h>
#include <stdbool.h>
#include "driverlib/rom.h"
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/pwm.h"
#include "driverlib/rom_map.h"
#include "driverlib/sysctl.h"


#include "driver_pwm.h"

//=== PWM0 output: PB6 ===

#define PWM_FREQ    20000

uint32_t pwm_period_ticks = 0;

void driver_pwm_init(void){
    //
    // Set the PWM clock to be equal to the system clock.
    //
    MAP_SysCtlPWMClockSet(SYSCTL_PWMDIV_1);

    //
    // The PWM peripheral must be enabled for use.
    //
    MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_PWM0);

    //
    // Enable the GPIO port that is used for the PWM output.
    //
    MAP_SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while(!MAP_SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB));

    //
    // Configure the PWM function for this pin.
    //
    MAP_GPIOPinConfigure(GPIO_PB6_M0PWM0);
    MAP_GPIOPinTypePWM(GPIO_PORTB_BASE, GPIO_PIN_6);

    //
    // Configure PWM0 to count down without synchronization. Simply start counting, without waiting for any other signal
    //
    MAP_PWMGenConfigure(PWM0_BASE, PWM_GEN_0, PWM_GEN_MODE_DOWN | PWM_GEN_MODE_NO_SYNC);

    //
    // Set the PWM period to 20kHz.  To calculate the appropriate parameter
    // use the following equation: N = (1 / f) * SysClk.  Where N is the
    // function parameter, f is the desired frequency, and SysClk is the
    // system clock frequency.
    //
    pwm_period_ticks = MAP_SysCtlClockGet() / PWM_FREQ;
    MAP_PWMGenPeriodSet(PWM0_BASE, PWM_GEN_0, pwm_period_ticks);

    //
    // Set initial duty cycle as 0
    //
    MAP_PWMPulseWidthSet(PWM0_BASE, PWM_OUT_0, 0);

    //
    // Enable the PWM Out Bit 0 (PB6) output signal.
    //
    MAP_PWMOutputState(PWM0_BASE, PWM_OUT_0_BIT, true);

    //
    // Enable the PWM generator block.
    //
    MAP_PWMGenEnable(PWM0_BASE, PWM_GEN_0);

}

//
// Ex.: Clock = 80MHz, PWM Freq = 20kHz
// pwm_period_ticks = 80M / 20k = 4000 ticks
// Select how many of those ticks are high -> That determines the duty cycle.
// Expects 'dc_ratio' in the range [0.0 to 1.0]
//
void driver_pwm_set_duty_cycle(float dc_ratio){
    uint32_t dc = (uint32_t)(dc_ratio * pwm_period_ticks);
    MAP_PWMPulseWidthSet(PWM0_BASE, PWM_OUT_0, dc);
}

    
