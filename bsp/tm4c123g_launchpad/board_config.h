#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

// --- Core Chip Facts (TM4C123G LaunchPad) ---
// The TM4C123GH6PM chip on the EK-TM4C123GXL board has 256KB of Flash and 32KB of SRAM.
#define CHIP_FLASH_SIZE             262144  // This is 256 * 1024
#define CHIP_RAM_SIZE               32768   // This is 32 * 1024
#define CHIP_HAS_FPU                1       // The Cortex-M4F core has a single-precision FPU
#define CHIP_HAS_FAST_RAM           0       // TM4C123G does NOT have CCM (Core Coupled Memory) RAM
#define CHIP_FAST_RAM_SIZE          0

// --- Board-Specific Hardware Facts (TM4C123G LaunchPad) ---
// The user-controllable green LED (LD2) is on port A.
#define USER_LED_PORT                       GPIOF
#define USER_LED_RED_PIN                    GPIO1
#define USER_LED_BLUE_PIN                   GPIO2
#define USER_LED_GREEN_PIN                  GPIO3

// The blue user button (B1) is on port C.
#define USER_BUTTON_PORT                GPIOF
#define USER_BUTTON_SW1_PIN             GPIO4
#define USER_BUTTON_SW2_PIN             GPIO0

// --- Core Architecture Facts (Cortex-M4) ---
// The TM4C123GXL series uses 4 bits for NVIC priority levels.
#define NVIC_PRIO_BITS              4

#endif // BOARD_CONFIG_H