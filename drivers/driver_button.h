#ifndef DRIVER_BUTTON_H
#define DRIVER_BUTTON_H

void driver_button_init(void);

void driver_enable_exti0_request(void);
void driver_disable_exti0_request(void);

void driver_enable_exti1_request(void);
void driver_disable_exti1_request(void);

void driver_reset_ext0_request(void);
void driver_reset_ext1_request(void);


#endif