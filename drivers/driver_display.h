#ifndef DRIVER_DISPLAY_H
#define DRIVER_DISPLAY_H

void driver_display_init(void);
void driver_display_write_char(char i);
void driver_display_clear_screen(void);
void driver_display_write_string(const char* str);
void driver_display_home(void);
void driver_display_write_int(int value);
void driver_display_write_uint(uint32_t value);
void driver_display_write_hex(uint32_t value);
void driver_display_set_cursor(uint8_t row, uint8_t col);
void driver_display_write_2digit(uint32_t num, uint8_t space);
void driver_display_clear_line(uint8_t line);


#endif