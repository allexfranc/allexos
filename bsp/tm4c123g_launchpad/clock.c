#include <stdint.h>
#include "allexos_config.h"
#include "board_config.h"
#include "driverlib/rom.h"
#include "driverlib/sysctl.h"
#include "inc/hw_memmap.h"

void bsp_clock_init(void) {
	
	#if OS_SYSTEM_CLOCK_HZ == 80000000
        ROM_SysCtlClockSet(SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    #elif OS_SYSTEM_CLOCK_HZ == 50000000
        ROM_SysCtlClockSet(SYSCTL_SYSDIV_4 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    #elif OS_SYSTEM_CLOCK_HZ == 40000000
        ROM_SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    #elif OS_SYSTEM_CLOCK_HZ == 20000000
        ROM_SysCtlClockSet(SYSCTL_SYSDIV_10 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    #elif OS_SYSTEM_CLOCK_HZ == 16000000
        ROM_SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    #else
        #error "Unsupported clock frequency for TM4C123G_LAUNCHPAD, Use: 80M, 50M, 40M, 20M, or 16M"

    #endif
}
