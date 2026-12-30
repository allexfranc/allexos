#ifndef DRIVER_GPIO_OUTPUT_H
#define DRIVER_GPIO_OUTPUT_H

void driver_motor_direction_init();
void driver_motor_direction_set_forward(void);
void driver_motor_direction_set_backward(void);
void driver_motor_direction_set_freewheel(void);
void driver_motor_direction_set_break(void);


#endif