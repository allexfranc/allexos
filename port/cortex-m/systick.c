#include <stdint.h>
#include "allexos_config.h"

// SysTick registers
#define SYST_CSR   (*((volatile uint32_t *)0xE000E010))
#define SYST_RVR   (*((volatile uint32_t *)0xE000E014))
#define SYST_CVR   (*((volatile uint32_t *)0xE000E018))

void systick_init(void) {
    SYST_RVR = (OS_SYSTEM_CLOCK_HZ / OS_TICK_RATE_HZ) - 1;
    SYST_CVR = 0;
    SYST_CSR = 7;
}