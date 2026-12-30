#ifndef DRIVER_QEI_H
#define DRIVER_QEI_H

void driver_qei_init(void);
uint16_t driver_qei_get_rpm(void);
int driver_qei_get_direction(void);

#endif