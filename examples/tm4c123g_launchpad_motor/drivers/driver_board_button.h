#ifndef DRIVER_BOARD_BUTTON_H
#define DRIVER_BOARD_BUTTON_H

void driver_board_button_init(void);
void driver_board_button_clear_interrupt(void);
void driver_board_button_enable_interrupt(void);
void driver_board_button_disable_interrupt(void);
void driver_board_button_register_interrupt_callback(void (*callback)(void));

#endif