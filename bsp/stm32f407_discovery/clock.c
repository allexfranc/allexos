#include <stdint.h>
#include "allexos_config.h"
#include "board_config.h"

// RCC Registers for STM32F407
#define RCC_CR       	(*((volatile uint32_t*)0x40023800))
#define RCC_PLLCFGR  	(*((volatile uint32_t*)0x40023804))
#define RCC_CFGR     	(*((volatile uint32_t*)0x40023808))
#define RCC_APB1ENR  	(*((volatile uint32_t*)0x40023840))
#define PWR_CR 			(*((volatile uint32_t*)0x40007000))


// RCC_CR bits
#define RCC_CR_HSEON     (1 << 16)
#define RCC_CR_HSERDY    (1 << 17)
#define RCC_CR_PLLON     (1 << 24)
#define RCC_CR_PLLRDY    (1 << 25)

// RCC_CFGR bits
#define RCC_CFGR_SW_PLL  	(2 << 0)
#define RCC_CFGR_SWS_PLL 	(2 << 2)

// Flash latency register
#define FLASH_ACR    	(*((volatile uint32_t*)0x40023C00))

// APB prescalers for 168MHz operation
#define APB1_PRESCALER   4  // APB1 = 42MHz max
#define APB2_PRESCALER   2  // APB2 = 84MHz max

static void configure_flash_latency(void) {
    // Read current value and clear only the LATENCY bits (bits 0-2)
    uint32_t acr = FLASH_ACR & ~0x07;
    
    #if OS_SYSTEM_CLOCK_HZ == 168000000
        acr |= 5;  // 5 wait states
    #elif OS_SYSTEM_CLOCK_HZ == 84000000
        acr |= 2;  // 2 wait states  
    #else
        acr |= 0;  // 0 wait states for 16MHz
    #endif
    
    // Enable prefetch, instruction and data caches
    acr |= (1 << 9) | (1 << 10) | (1 << 11);  // PRFTEN, ICEN, DCEN
    
    FLASH_ACR = acr;
}

#if OS_SYSTEM_CLOCK_HZ == 168000000
static void init_pll_168mhz(void) {
    // For 8MHz HSE: 8MHz/8 * 336 / 2 = 168MHz
    // PLL_M = 8, PLL_N = 336, PLL_P = 2, PLL_Q = 7
    
    // Enable HSE
    RCC_CR |= RCC_CR_HSEON;
    while(!(RCC_CR & RCC_CR_HSERDY));
    
    // Configure PLL
    RCC_PLLCFGR = (8 << 0)      |  // PLL_M = 8
                  (336 << 6)    |  // PLL_N = 336
                  (0 << 16)     |  // PLL_P = 2 (00 = /2)
                  (1 << 22)     |  // HSE as PLL source
                  (7 << 24);       // PLL_Q = 7
    
    // Enable PLL
    RCC_CR |= RCC_CR_PLLON;
    while(!(RCC_CR & RCC_CR_PLLRDY));
    
    // Set APB prescalers
    RCC_CFGR |= (5 << 10);  // APB1 = /4
    RCC_CFGR |= (4 << 13);  // APB2 = /2
    
    // Switch to PLL
    RCC_CFGR |= RCC_CFGR_SW_PLL;
    while((RCC_CFGR & (3 << 2)) != RCC_CFGR_SWS_PLL);
}

#elif OS_SYSTEM_CLOCK_HZ == 84000000
static void init_pll_84mhz(void) {
    // For 8MHz HSE: 8MHz/8 * 336 / 4 = 84MHz
    // Enable HSE
    RCC_CR |= RCC_CR_HSEON;
    while(!(RCC_CR & RCC_CR_HSERDY));
    
    // Configure PLL
    RCC_PLLCFGR = (8 << 0)      |  // PLL_M = 8
                  (336 << 6)    |  // PLL_N = 336
                  (1 << 16)     |  // PLL_P = 4 (01 = /4)
                  (1 << 22)     |  // HSE as PLL source
                  (7 << 24);       // PLL_Q = 7
    
    // Enable PLL
    RCC_CR |= RCC_CR_PLLON;
    while(!(RCC_CR & RCC_CR_PLLRDY));
    
    // Set APB prescalers
    RCC_CFGR |= (4 << 10);  // APB1 = /2
    // APB2 = /1 (no prescaler needed at 84MHz)
    
    // Switch to PLL
    RCC_CFGR |= RCC_CFGR_SW_PLL;
    while((RCC_CFGR & (3 << 2)) != RCC_CFGR_SWS_PLL);
}

#elif OS_SYSTEM_CLOCK_HZ == 16000000
static void init_hsi_16mhz(void) {
    // STM32F407_DISCOVERY starts with HSI by default
    // Just keep using it, no PLL needed
    // HSI is already on and selected
}
#endif

void bsp_clock_init(void) {
	
	 // 1. FIRST: Set voltage scaling for target frequency
    #if OS_SYSTEM_CLOCK_HZ > 144000000
        RCC_APB1ENR |= (1 << 28);  // Enable PWR clock
        PWR_CR |= (3 << 14);        // Scale 1 for >144MHz
    #elif OS_SYSTEM_CLOCK_HZ > 120000000
        RCC_APB1ENR |= (1 << 28);  
        PWR_CR |= (2 << 14);        // Scale 2 for >120MHz
    #endif
	
    // Configure flash wait states next
    configure_flash_latency();
    
    #if OS_SYSTEM_CLOCK_HZ == 168000000
        init_pll_168mhz();
    #elif OS_SYSTEM_CLOCK_HZ == 84000000
        init_pll_84mhz();
    #elif OS_SYSTEM_CLOCK_HZ == 16000000
        init_hsi_16mhz();
    #else
        #error "Unsupported clock frequency for STM32F407_DISCOVERY"
    #endif
}
