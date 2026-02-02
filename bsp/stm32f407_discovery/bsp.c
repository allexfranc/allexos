#include "bsp.h"
#include "allexos_config.h"
#include "board_config.h"
#include "nvic.h"

#if OS_USES_LIB_OPEN_CM3 == 1
	#include <libopencm3/stm32/rcc.h> 
#endif
// SysTick registers
#define SYST_CSR   (*((volatile uint32_t *)0xE000E010))
#define SYST_RVR   (*((volatile uint32_t *)0xE000E014))
#define SYST_CVR   (*((volatile uint32_t *)0xE000E018))


void bsp_clock_init(void); // This function is implemented in clock.c

static void bsp_systick_init(void);

void bsp_init(void) {
	// 0. Disable Global Interrupts!
	__asm volatile ("cpsid i");
    // 1. Configure the system clock to the speed defined in allexos_config.h
    bsp_clock_init();
	
	#if OS_USES_LIB_OPEN_CM3 == 1
    // Sync the libopencm3 state with our bare-metal configuration.
    // This informs the library of the correct clock speeds we just set
    // based on the configuration for the STM32F407 Discovery board.
		#if OS_SYSTEM_CLOCK_HZ == 168000000
			rcc_ahb_frequency  = 168000000;
			rcc_apb1_frequency = 42000000;  // HCLK(168) / 4
			rcc_apb2_frequency = 84000000;   // HCLK(168) / 2
		#elif OS_SYSTEM_CLOCK_HZ == 84000000
			rcc_ahb_frequency  = 84000000;
			rcc_apb1_frequency = 42000000;  // HCLK(84) / 2
			rcc_apb2_frequency = 84000000;   // HCLK(84) / 1
		#elif OS_SYSTEM_CLOCK_HZ == 16000000
			// Running on HSI, no prescalers are set.
			rcc_ahb_frequency  = 16000000;
			rcc_apb1_frequency = 16000000;  // HCLK(16) / 1
			rcc_apb2_frequency = 16000000;  // HCLK(16) / 1
		#else
			#error "Unsupported OS_SYSTEM_CLOCK_HZ for libopencm3 sync on Discovery board"
		#endif
	#endif
	
	// 2. setup nvic
	nvic_init();

    // 3. Configure the SysTick timer to fire at the OS tick rate.
    //    This must happen AFTER the clock is configured.
    bsp_systick_init();
}

static void bsp_systick_init(void) {
    SYST_RVR = (OS_SYSTEM_CLOCK_HZ / OS_TICK_RATE_HZ) - 1;
    SYST_CVR = 0;
    SYST_CSR = 7;
}