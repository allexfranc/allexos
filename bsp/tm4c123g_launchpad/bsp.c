#include "bsp.h"
#include "allexos_config.h"
#include "board_config.h"
#include "nvic.h"
#include "clock.h"
#include "systick.h"

void bsp_init(void) {
	// 0. Disable Global Interrupts!
	__asm volatile ("cpsid i");
    // 1. Configure the system clock to the speed defined in allexos_config.h
    bsp_clock_init();
	
	// 2. setup nvic
	nvic_init();

    // 3. Configure the SysTick timer to fire at the OS tick rate.
    //    This must happen AFTER the clock is configured.
    systick_init();
}
