#ifndef DRIVER_CAN_H
#define DRIVER_CAN_H

#include <stdint.h>

//=== Enable CAN driver on PB4 RX PB5 RX===

void driver_can_init(void);
void driver_can_send_status(uint32_t msg_id, uint8_t msg_length, uint8_t *msg_data);

#endif