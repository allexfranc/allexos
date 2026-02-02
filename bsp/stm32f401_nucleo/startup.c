// startup.c - Adapted for STM32F401RE
#include <stdint.h>

// Linker-provided symbol for the top of the stack
extern uint32_t _estack;

// --- Forward declarations of the handlers ---
void Default_Handler(void);
// Core exception handlers
void Reset_Handler(void);
void NMI_Handler(void)              __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)              __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)           __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)          __attribute__((weak, alias("Default_Handler")));

// Peripheral interrupt handlers for STM32F401RE
void WWDG_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void)    __attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream0_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream1_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream4_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream5_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream6_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
// CAN1 does not exist on F401
void EXTI9_5_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_TIM9_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
// USART3 does not exist on F401
void EXTI15_10_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
// TIM8 does not exist on F401
void DMA1_Stream7_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
// FSMC does not exist on F401
void SDIO_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
// UART4, UART5, TIM6, TIM7 do not exist on F401
void DMA2_Stream0_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream1_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream2_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream3_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream4_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
// ETH, CAN2 do not exist on F401
void OTG_FS_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream5_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream6_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream7_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void USART6_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void I2C3_EV_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C3_ER_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
// OTG_HS, DCMI, CRYP, HASH_RNG do not exist on F401
void FPU_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void SPI4_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));


// --- The Vector Table ---
// Placed in the ".vectors" section, which the linker script places at the start of flash.
__attribute__((section(".vectors")))
const uint32_t vector_table[] = {
    // --- Core Exceptions ---
    (uint32_t)&_estack,             // 0: Initial Stack Pointer
    (uint32_t)Reset_Handler,        // 1: Reset
    (uint32_t)NMI_Handler,          // 2: Non-Maskable Interrupt
    (uint32_t)HardFault_Handler,    // 3: Hard Fault
    (uint32_t)MemManage_Handler,    // 4: Memory Management Fault
    (uint32_t)BusFault_Handler,     // 5: Bus Fault
    (uint32_t)UsageFault_Handler,   // 6: Usage Fault
    0, 0, 0, 0,                     // 7-10: Reserved
    (uint32_t)SVC_Handler,          // 11: Supervisor Call
    (uint32_t)DebugMon_Handler,     // 12: Debug Monitor
    0,                              // 13: Reserved
    (uint32_t)PendSV_Handler,       // 14: Pendable Service
    (uint32_t)SysTick_Handler,      // 15: System Tick Timer

    // --- Peripheral Interrupts (IRQs) ---
    (uint32_t)WWDG_IRQHandler,          // 16: Window Watchdog (IRQ0)
    (uint32_t)PVD_IRQHandler,           // 17: PVD through EXTI Line (IRQ1)
    (uint32_t)TAMP_STAMP_IRQHandler,    // 18: Tamper and TimeStamp (IRQ2)
    (uint32_t)RTC_WKUP_IRQHandler,      // 19: RTC Wakeup (IRQ3)
    (uint32_t)FLASH_IRQHandler,         // 20: FLASH (IRQ4)
    (uint32_t)RCC_IRQHandler,           // 21: RCC (IRQ5)
    (uint32_t)EXTI0_IRQHandler,         // 22: EXTI Line0 (IRQ6)
    (uint32_t)EXTI1_IRQHandler,         // 23: EXTI Line1 (IRQ7)
    (uint32_t)EXTI2_IRQHandler,         // 24: EXTI Line2 (IRQ8)
    (uint32_t)EXTI3_IRQHandler,         // 25: EXTI Line3 (IRQ9)
    (uint32_t)EXTI4_IRQHandler,         // 26: EXTI Line4 (IRQ10)
    (uint32_t)DMA1_Stream0_IRQHandler,  // 27: DMA1 Stream 0 (IRQ11)
    (uint32_t)DMA1_Stream1_IRQHandler,  // 28: DMA1 Stream 1 (IRQ12)
    (uint32_t)DMA1_Stream2_IRQHandler,  // 29: DMA1 Stream 2 (IRQ13)
    (uint32_t)DMA1_Stream3_IRQHandler,  // 30: DMA1 Stream 3 (IRQ14)
    (uint32_t)DMA1_Stream4_IRQHandler,  // 31: DMA1 Stream 4 (IRQ15)
    (uint32_t)DMA1_Stream5_IRQHandler,  // 32: DMA1 Stream 5 (IRQ16)
    (uint32_t)DMA1_Stream6_IRQHandler,  // 33: DMA1 Stream 6 (IRQ17)
    (uint32_t)ADC_IRQHandler,           // 34: ADC1 (IRQ18)
    (uint32_t)Default_Handler,          // 35: Reserved (was CAN1_TX)
    (uint32_t)Default_Handler,          // 36: Reserved (was CAN1_RX0)
    (uint32_t)Default_Handler,          // 37: Reserved (was CAN1_RX1)
    (uint32_t)Default_Handler,          // 38: Reserved (was CAN1_SCE)
    (uint32_t)EXTI9_5_IRQHandler,       // 39: EXTI Line[9:5] (IRQ23)
    (uint32_t)TIM1_BRK_TIM9_IRQHandler, // 40: TIM1 Break and TIM9 (IRQ24)
    (uint32_t)TIM1_UP_TIM10_IRQHandler, // 41: TIM1 Update and TIM10 (IRQ25)
    (uint32_t)TIM1_TRG_COM_TIM11_IRQHandler, // 42: TIM1 Trig/Comm and TIM11 (IRQ26)
    (uint32_t)TIM1_CC_IRQHandler,       // 43: TIM1 Capture Compare (IRQ27)
    (uint32_t)TIM2_IRQHandler,          // 44: TIM2 (IRQ28)
    (uint32_t)TIM3_IRQHandler,          // 45: TIM3 (IRQ29)
    (uint32_t)TIM4_IRQHandler,          // 46: TIM4 (IRQ30)
    (uint32_t)I2C1_EV_IRQHandler,       // 47: I2C1 Event (IRQ31)
    (uint32_t)I2C1_ER_IRQHandler,       // 48: I2C1 Error (IRQ32)
    (uint32_t)I2C2_EV_IRQHandler,       // 49: I2C2 Event (IRQ33)
    (uint32_t)I2C2_ER_IRQHandler,       // 50: I2C2 Error (IRQ34)
    (uint32_t)SPI1_IRQHandler,          // 51: SPI1 (IRQ35)
    (uint32_t)SPI2_IRQHandler,          // 52: SPI2 (IRQ36)
    (uint32_t)USART1_IRQHandler,        // 53: USART1 (IRQ37)
    (uint32_t)USART2_IRQHandler,        // 54: USART2 (IRQ38)
    (uint32_t)Default_Handler,          // 55: Reserved (was USART3)
    (uint32_t)EXTI15_10_IRQHandler,    // 56: EXTI Line[15:10] (IRQ40)
    (uint32_t)RTC_Alarm_IRQHandler,     // 57: RTC Alarm (IRQ41)
    (uint32_t)OTG_FS_WKUP_IRQHandler,   // 58: USB OTG FS Wakeup (IRQ42)
    (uint32_t)Default_Handler,          // 59: Reserved (was TIM8_BRK_TIM12)
    (uint32_t)Default_Handler,          // 60: Reserved (was TIM8_UP_TIM13)
    (uint32_t)Default_Handler,          // 61: Reserved (was TIM8_TRG_COM_TIM14)
    (uint32_t)Default_Handler,          // 62: Reserved (was TIM8_CC)
    (uint32_t)DMA1_Stream7_IRQHandler,  // 63: DMA1 Stream 7 (IRQ47)
    (uint32_t)Default_Handler,          // 64: Reserved (was FSMC)
    (uint32_t)SDIO_IRQHandler,          // 65: SDIO (IRQ49)
    (uint32_t)TIM5_IRQHandler,          // 66: TIM5 (IRQ50)
    (uint32_t)SPI3_IRQHandler,          // 67: SPI3 (IRQ51)
    (uint32_t)Default_Handler,          // 68: Reserved (was UART4)
    (uint32_t)Default_Handler,          // 69: Reserved (was UART5)
    (uint32_t)Default_Handler,          // 70: Reserved (was TIM6_DAC)
    (uint32_t)Default_Handler,          // 71: Reserved (was TIM7)
    (uint32_t)DMA2_Stream0_IRQHandler,  // 72: DMA2 Stream 0 (IRQ56)
    (uint32_t)DMA2_Stream1_IRQHandler,  // 73: DMA2 Stream 1 (IRQ57)
    (uint32_t)DMA2_Stream2_IRQHandler,  // 74: DMA2 Stream 2 (IRQ58)
    (uint32_t)DMA2_Stream3_IRQHandler,  // 75: DMA2 Stream 3 (IRQ59)
    (uint32_t)DMA2_Stream4_IRQHandler,  // 76: DMA2 Stream 4 (IRQ60)
    (uint32_t)Default_Handler,          // 77: Reserved (was ETH)
    (uint32_t)Default_Handler,          // 78: Reserved (was ETH_WKUP)
    (uint32_t)Default_Handler,          // 79: Reserved (was CAN2_TX)
    (uint32_t)Default_Handler,          // 80: Reserved (was CAN2_RX0)
    (uint32_t)Default_Handler,          // 81: Reserved (was CAN2_RX1)
    (uint32_t)Default_Handler,          // 82: Reserved (was CAN2_SCE)
    (uint32_t)OTG_FS_IRQHandler,        // 83: USB OTG FS (IRQ67)
    (uint32_t)DMA2_Stream5_IRQHandler,  // 84: DMA2 Stream 5 (IRQ68)
    (uint32_t)DMA2_Stream6_IRQHandler,  // 85: DMA2 Stream 6 (IRQ69)
    (uint32_t)DMA2_Stream7_IRQHandler,  // 86: DMA2 Stream 7 (IRQ70)
    (uint32_t)USART6_IRQHandler,        // 87: USART6 (IRQ71)
    (uint32_t)I2C3_EV_IRQHandler,       // 88: I2C3 Event (IRQ72)
    (uint32_t)I2C3_ER_IRQHandler,       // 89: I2C3 Error (IRQ73)
    (uint32_t)Default_Handler,          // 90: Reserved (was OTG_HS_EP1_OUT)
    (uint32_t)Default_Handler,          // 91: Reserved (was OTG_HS_EP1_IN)
    (uint32_t)Default_Handler,          // 92: Reserved (was OTG_HS_WKUP)
    (uint32_t)Default_Handler,          // 93: Reserved (was OTG_HS)
    (uint32_t)Default_Handler,          // 94: Reserved (was DCMI)
    (uint32_t)Default_Handler,          // 95: Reserved (was CRYP)
    (uint32_t)Default_Handler,          // 96: Reserved (was HASH_RNG)
    (uint32_t)FPU_IRQHandler,           // 97: FPU (IRQ81)
    (uint32_t)Default_Handler,          // 98: Reserved
    (uint32_t)SPI4_IRQHandler           // 99: SPI4 (IRQ83)
};

// --- Handler Implementations ---

// Default handler for interrupts that are not implemented.
// It's a weak symbol, so it can be overridden by user-defined handlers.
void Default_Handler(void) {
    while(1);
}

// The Reset_Handler is the entry point of the program.
// This implementation is generic and portable. NO CHANGES NEEDED HERE.
void Reset_Handler(void) {
    // Copy the .data section from Flash to RAM
    extern uint32_t _sdata, _edata, _sidata;
    uint32_t *src = &_sidata;  // Source is in Flash
    uint32_t *dst = &_sdata;   // Destination is in RAM
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    // Zero-fill the .bss section in RAM
    extern uint32_t _sbss, _ebss;
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    // Call the application's main function
    extern int main(void);
    main();

    // If main() returns, loop forever.
    while(1);
}