#ifndef DRIVER_UART_H
#define DRIVER_UART_H

#include <stdint.h>

void driver_uart_init(uint32_t baud_rate);
void driver_usart_send_blocking(uint16_t data);
void driver_usart_send_string(const char *str);
void driver_usart_print_value(const char *label, uint16_t value);
int driver_uart_read_noblock(void);

#endif
