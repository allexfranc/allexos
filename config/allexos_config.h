#ifndef ALLEXOS_CONFIG_H
#define ALLEXOS_CONFIG_H

// =========================================================================
// === USER CONFIGURATION: The user only needs to edit this section. ===
// =========================================================================

// 1. Select the target hardware board.
//    Uncomment the line for the board you are building for.
// -------------------------------------------------------------------------
#define TARGET_BOARD    		stm32f407_discovery
//#define TARGET_BOARD  stm32f401_nucleo


// 2. Set the desired system clock speed for the application.
//    The BSP for the selected board will validate if this speed is possible.
// -------------------------------------------------------------------------
#define OS_SYSTEM_CLOCK_HZ  	168000000


// 3. Configure OS features and limits.
// -------------------------------------------------------------------------
#define OS_MAX_TASKS            32      // Maximum number of tasks the OS can manage.
#define OS_TICK_RATE_HZ         1000    // Frequency of the OS tick interrupt (1000 = 1ms).
#define OS_SCHEDULER_QUANTUM_MS 10      // Default time slice for round-robin scheduling.
#define OS_MIN_STACK_SIZE       256     // Minimum stack size in bytes for any task.
#define OS_MSP_STACK_SIZE		4096	// 4KB stack size as default
#define OS_USES_LIB_OPEN_CM3	1		// Uses the libopencm3

// 4. Enable or disable OS modules to save memory. (1 = Enabled, 0 = Disabled)
// -------------------------------------------------------------------------
#define OS_USE_MUTEX            1
#define OS_USE_SEMAPHORE        1
#define OS_USE_MESSAGE_QUEUE    1
#define OS_USE_TIMER			1
#define OS_USE_FPU              1

// =========================================================================
// === AUTOMATIC CONFIGURATION: Do not change anything below this line. ===
// =========================================================================

// Include the board-specific hardware configuration based on the user's selection.
// This file contains the actual hardware facts like RAM/Flash size and crystal speed.
#if TARGET_BOARD == stm32f407_discovery
    #include "board_config.h" // The path is now removed
#elif TARGET_BOARD == stm32f401_nucleo
    #include "board_config.h" // The path is now removed
#else
    #error "No valid TARGET_BOARD selected in allexos_config.h"
#endif


// --- Compile-time checks for user settings ---
#if OS_MAX_TASKS > 255
    #error "OS_MAX_TASKS must be <= 255"
#endif

#if OS_TICK_RATE_HZ > 10000
    #error "OS_TICK_RATE_HZ is dangerously high. Max is 10000."
#endif

#if OS_MIN_STACK_SIZE < 256
    #error "OS_MIN_STACK_SIZE is too small. Minimum is 256 bytes."
#endif

#endif // ALLEXOS_CONFIG_H
