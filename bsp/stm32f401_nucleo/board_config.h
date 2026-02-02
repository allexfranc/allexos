#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

// --- Core Chip Facts (STM32F401RE) ---
// The STM32F401RE chip on the Nucleo-64 board has 512KB of Flash and 96KB of SRAM.
#define CHIP_FLASH_SIZE             524288  // This is 512 * 1024
#define CHIP_RAM_SIZE               98304   // This is 96 * 1024
#define CHIP_HAS_FPU                1       // The Cortex-M4F core has a single-precision FPU
#define CHIP_HAS_FAST_RAM           0       // STM32F401 does NOT have CCM (Core Coupled Memory) RAM
#define CHIP_FAST_RAM_SIZE          0

// --- Board-Specific Hardware Facts (NUCLEO-F401RE) ---
// The Nucleo-64 board provides an 8MHz clock signal from the ST-LINK debugger's
// oscillator to the main MCU's HSE (High-Speed External) clock input pins.
#define EXTERNAL_CRYSTAL_HZ         8000000

// The user-controllable green LED (LD2) is on port A.
#define USER_LED_PORT               GPIOA
#define USER_LED_PIN                GPIO5   // LD2 (Green LED) is on PA5

// The blue user button (B1) is on port C.
#define USER_BUTTON_PORT            GPIOC
#define USER_BUTTON_PIN             GPIO13

// --- Core Architecture Facts (Cortex-M4) ---
// The STM32F4 series uses 4 bits for NVIC priority levels.
#define NVIC_PRIO_BITS              4

#endif // BOARD_CONFIG_H