#ifndef NVIC_H
#define NVIC_H
#include <stdint.h>

// Basic
void nvic_init(void);
void nvic_enable_irq(uint8_t irq_number, uint8_t priority);
void nvic_disable_irq(uint8_t irq_number);
void nvic_set_pending_irq(uint8_t irq_number);
void nvic_clear_pending_irq(uint8_t irq_number);
void nvic_set_priority(uint8_t irq_number, uint8_t priority);  // Change without disable/enable

#endif