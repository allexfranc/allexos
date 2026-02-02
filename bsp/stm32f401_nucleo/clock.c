#include <stdint.h>
#include "allexos_config.h"
#include "board_config.h"

// --- Register Definitions ---
// These register addresses are the same for STM32F401 and STM32F407
#define RCC_CR          (*((volatile uint32_t*)0x40023800))
#define RCC_PLLCFGR     (*((volatile uint32_t*)0x40023804))
#define RCC_CFGR        (*((volatile uint32_t*)0x40023808))
#define RCC_APB1ENR     (*((volatile uint32_t*)0x40023840))
#define PWR_CR          (*((volatile uint32_t*)0x40007000))
#define FLASH_ACR       (*((volatile uint32_t*)0x40023C00))


// --- RCC_CR Bit Definitions (Unchanged) ---
#define RCC_CR_HSEON    (1 << 16)
#define RCC_CR_HSERDY   (1 << 17)
#define RCC_CR_PLLON    (1 << 24)
#define RCC_CR_PLLRDY   (1 << 25)

// --- RCC_CFGR Bit Definitions (Unchanged) ---
#define RCC_CFGR_SW_PLL     (2 << 0)
#define RCC_CFGR_SWS_PLL    (2 << 2)

// --- FLASH_ACR Bit Definitions ---
#define FLASH_ACR_PRFTEN    (1 << 8)
#define FLASH_ACR_ICEN      (1 << 9)
#define FLASH_ACR_DCEN      (1 << 10)


static void configure_flash_latency(void) {
    // Read current value and clear only the LATENCY bits (bits 0-2)
    uint32_t acr = FLASH_ACR & ~0x07;

    // Set wait states based on HCLK frequency for STM32F401 (VDD > 2.7V)
    #if OS_SYSTEM_CLOCK_HZ == 84000000
        acr |= 2;  // 2 wait states for 60 < HCLK <= 84 MHz
    #elif OS_SYSTEM_CLOCK_HZ > 0 // Handles 16MHz and other potential lower speeds
        acr |= 0;  // 0 wait states for HCLK <= 30 MHz
    #endif

    // Enable prefetch, instruction cache, and data cache
    acr |= FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;

    FLASH_ACR = acr;
}


#if OS_SYSTEM_CLOCK_HZ == 84000000
static void init_pll_84mhz(void) {
    // --- PLL Configuration for STM32F401 to get 84MHz SYSCLK and 48MHz for USB ---
    // Source: 8MHz from ST-LINK (HSE)
    // Formula: SYSCLK = (HSE / PLLM) * PLLN / PLLP
    // We need:
    // 1. PLL input clock (HSE/PLLM) = 2MHz
    //    8MHz / 4 = 2MHz                => PLLM = 4
    // 2. VCO clock = (PLL input) * PLLN. Must be 192-432 MHz.
    //    2MHz * 168 = 336MHz              => PLLN = 168
    // 3. SYSCLK = VCO / PLLP = 84MHz
    //    336MHz / 4 = 84MHz               => PLLP = 4 (encoded as 0b01)
    // 4. USB Clock = VCO / PLLQ = 48MHz
    //    336MHz / 7 = 48MHz               => PLLQ = 7

    // Enable HSE
    RCC_CR |= RCC_CR_HSEON;
    while(!(RCC_CR & RCC_CR_HSERDY));

    // Configure PLL with the new parameters
    RCC_PLLCFGR = (4 << 0)      |  // PLL_M = 4
                  (168 << 6)    |  // PLL_N = 168
                  (1 << 16)     |  // PLL_P = 4 (encoded as 0b01)
                  (1 << 22)     |  // HSE as PLL source
                  (7 << 24);       // PLL_Q = 7

    // Enable PLL
    RCC_CR |= RCC_CR_PLLON;
    while(!(RCC_CR & RCC_CR_PLLRDY));

    // Set APB prescalers for 84MHz operation
    // AHB prescaler = /1 (HCLK = 84MHz)
    // APB1 prescaler = /2 (PCLK1 = 42MHz max)
    // APB2 prescaler = /1 (PCLK2 = 84MHz max)
    uint32_t cfgr = RCC_CFGR;
    cfgr &= ~((0b111 << 10) | (0b111 << 13)); // Clear APB1 and APB2 bits
    cfgr |= (4 << 10);                       // APB1 = /2
    // No change for APB2 = /1
    RCC_CFGR = cfgr;

    // Switch system clock source to PLL
    RCC_CFGR |= RCC_CFGR_SW_PLL;
    while((RCC_CFGR & (3 << 2)) != RCC_CFGR_SWS_PLL);
}

#elif OS_SYSTEM_CLOCK_HZ == 16000000
static void init_hsi_16mhz(void) {
    // The STM32F401 starts up using the 16MHz HSI clock by default.
    // No configuration is needed to run at this speed.
}
#endif

void bsp_clock_init(void) {
    // 1. Configure Power Voltage Scaling
    // To run at frequencies > 60MHz, the STM32F401 requires Voltage Scale 1.
    #if OS_SYSTEM_CLOCK_HZ > 60000000
        // Enable Power Controller Clock
        RCC_APB1ENR |= (1 << 28);
        // Set VOS bit (14) to 1 for Scale 1
        PWR_CR |= (1 << 14);
    #endif

    // 2. Configure flash wait states for the target frequency
    configure_flash_latency();

    // 3. Configure and enable the appropriate clock source (PLL or HSI)
    #if OS_SYSTEM_CLOCK_HZ == 84000000
        init_pll_84mhz();
    #elif OS_SYSTEM_CLOCK_HZ == 16000000
        init_hsi_16mhz();
    #else
        #error "Unsupported OS_SYSTEM_CLOCK_HZ value for NUCLEO-F401RE. Must be 84000000 or 16000000."
    #endif
}