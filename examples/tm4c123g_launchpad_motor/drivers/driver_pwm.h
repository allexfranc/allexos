#ifndef DRIVER_PWM_H
#define DRIVER_PWM_H

//=== PWM0 output: PB6 ===

void driver_pwm_init(void);
void driver_pwm_set_duty_cycle(float dc_ratio);

#endif