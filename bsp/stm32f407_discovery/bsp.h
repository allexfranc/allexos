#ifndef BSP_H
#define BSP_H

#include <stdint.h>

/**
 * @brief Initializes all board-specific hardware.
 * * This is the main entry point for the BSP. It configures the system clock,
 * the OS tick timer, and any essential on-board peripherals like LEDs.
 * This MUST be the first function called in main().
 */
void bsp_init(void);

#endif // BSP_H