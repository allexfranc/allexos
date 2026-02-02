#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

typedef void (*timer_callback_t)(void *arg);

typedef struct timer{
	struct timer* next;
	uint8_t is_periodic;
	uint32_t period_tick_number; //number of ticks for the requested milliseconds
	uint8_t is_active;
	uint32_t expiration_tick;
	timer_callback_t callback_function;
    void* callback_arg;
} timer_t;


void timer_init(timer_t* timer, uint32_t period_ms, timer_callback_t callback, void* arg, uint8_t is_periodic);
void timer_start(timer_t* timer_to_start);
void timer_stop(timer_t* timer_to_stop);
void timer_reset(timer_t* timer);
void timer_service_init(void);
void timer_service_tick_signal(void);

#endif