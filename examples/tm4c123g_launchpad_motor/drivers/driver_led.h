#ifndef DRIVER_LED_H
#define DRIVER_LED_H

void driver_leds_init(void);
void driver_leds_set_red_state(bool state);
void driver_leds_set_green_state(bool state);
void driver_leds_set_blue_state(bool state);

#endif