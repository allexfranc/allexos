#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

// --- Core Chip Facts ---
// The STM32F407VG chip on the Discovery board has 1MB of Flash and 192KB(128KB + 64KB) of SRAM
#define CHIP_FLASH_SIZE         	1048576 // This is 1024 * 1024
#define CHIP_RAM_SIZE           	114668  // This is 112 * 1024 TODO, fix this!, theres bank 1, bank2, CCR of 64k, not contiguous
#define CHIP_HAS_FPU				1
#define CHIP_HAS_FAST_RAM			1
#define CHIP_FAST_RAM_SIZE			65536
// --- Board-Specific Hardware Facts ---
// The Discovery board uses an 8MHz external crystal (HSE)
#define EXTERNAL_CRYSTAL_HZ     	8000000

// The user-controllable LEDs are on port D
#define USER_LED_PORT           	GPIOD
#define USER_LED_GREEN_PIN      	GPIO12
#define USER_LED_ORANGE_PIN     	GPIO13
#define USER_LED_RED_PIN        	GPIO14
#define USER_LED_BLUE_PIN       	GPIO15

// The blue user button is on port A
#define USER_BUTTON_PORT        	GPIOA
#define USER_BUTTON_PIN         	GPIO0

// NVIC
# define NVIC_PRIO_BITS				4


#endif