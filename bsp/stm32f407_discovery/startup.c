// startup.c - The not so minimum to boot
#include <stdint.h>

extern uint32_t _estack;

// Forward declarations of the handlers
void Default_Handler(void);
// Core exceptions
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

// Peripheral interrupts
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
void CAN1_TX_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void CAN1_RX0_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void CAN1_RX1_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void CAN1_SCE_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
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
void USART3_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void TIM8_BRK_TIM12_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_UP_TIM13_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_TRG_COM_TIM14_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_CC_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream7_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void FSMC_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void SDIO_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void UART4_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void UART5_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void TIM6_DAC_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void TIM7_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream1_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream2_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream3_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream4_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void ETH_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void ETH_WKUP_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void CAN2_TX_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void CAN2_RX0_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void CAN2_RX1_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void CAN2_SCE_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void OTG_FS_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream5_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream6_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream7_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void USART6_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void I2C3_EV_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C3_ER_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void OTG_HS_EP1_OUT_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_EP1_IN_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_WKUP_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void OTG_HS_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void DCMI_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void CRYP_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void HASH_RNG_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void FPU_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));



// The vector table - MUST be at exactly 0x08000000
__attribute__((section(".vectors")))
const unsigned int vector_table[] = {
    (uint32_t)&_estack,                     // 0: Stack pointer
    (uint32_t)Reset_Handler,                // 1: Reset
    (uint32_t)NMI_Handler,                  // 2: NMI
    (uint32_t)HardFault_Handler,            // 3: HardFault
    (uint32_t)MemManage_Handler,            // 4: MemManage
    (uint32_t)BusFault_Handler,             // 5: BusFault
    (uint32_t)UsageFault_Handler,           // 6: UsageFault
    0, 0, 0, 0,                             // 7-10: Reserved
    (uint32_t)SVC_Handler,                  // 11: SVCall
    (uint32_t)DebugMon_Handler,             // 12: Debug Monitor
    0,                                       // 13: Reserved
    (uint32_t)PendSV_Handler,               // 14: PendSV
    (uint32_t)SysTick_Handler,              // 15: SysTick
    
    // External Interrupts start here (positions 16+)
    (uint32_t)WWDG_IRQHandler,              // 16: WWDG (IRQ0)
    (uint32_t)PVD_IRQHandler,               // 17: PVD (IRQ1)
    (uint32_t)TAMP_STAMP_IRQHandler,        // 18: TAMP_STAMP (IRQ2)
    (uint32_t)RTC_WKUP_IRQHandler,          // 19: RTC_WKUP (IRQ3)
    (uint32_t)FLASH_IRQHandler,             // 20: FLASH (IRQ4)
    (uint32_t)RCC_IRQHandler,               // 21: RCC (IRQ5)
    (uint32_t)EXTI0_IRQHandler,             // 22: EXTI0 (IRQ6)
    (uint32_t)EXTI1_IRQHandler,             // 23: EXTI1 (IRQ7)
    (uint32_t)EXTI2_IRQHandler,             // 24: EXTI2 (IRQ8)
    (uint32_t)EXTI3_IRQHandler,             // 25: EXTI3 (IRQ9)
    (uint32_t)EXTI4_IRQHandler,             // 26: EXTI4 (IRQ10)
    (uint32_t)DMA1_Stream0_IRQHandler,      // 27: DMA1 Stream0 (IRQ11)
    (uint32_t)DMA1_Stream1_IRQHandler,      // 28: DMA1 Stream1 (IRQ12)
    (uint32_t)DMA1_Stream2_IRQHandler,      // 29: DMA1 Stream2 (IRQ13)
    (uint32_t)DMA1_Stream3_IRQHandler,      // 30: DMA1 Stream3 (IRQ14)
    (uint32_t)DMA1_Stream4_IRQHandler,      // 31: DMA1 Stream4 (IRQ15)
    (uint32_t)DMA1_Stream5_IRQHandler,      // 32: DMA1 Stream5 (IRQ16)
    (uint32_t)DMA1_Stream6_IRQHandler,      // 33: DMA1 Stream6 (IRQ17)
    (uint32_t)ADC_IRQHandler,               // 34: ADC1, ADC2, ADC3 (IRQ18)
    (uint32_t)CAN1_TX_IRQHandler,           // 35: CAN1 TX (IRQ19)
    (uint32_t)CAN1_RX0_IRQHandler,          // 36: CAN1 RX0 (IRQ20)
    (uint32_t)CAN1_RX1_IRQHandler,          // 37: CAN1 RX1 (IRQ21)
    (uint32_t)CAN1_SCE_IRQHandler,          // 38: CAN1 SCE (IRQ22)
    (uint32_t)EXTI9_5_IRQHandler,           // 39: EXTI Line[9:5] (IRQ23)
    (uint32_t)TIM1_BRK_TIM9_IRQHandler,     // 40: TIM1 Break and TIM9 (IRQ24)
    (uint32_t)TIM1_UP_TIM10_IRQHandler,     // 41: TIM1 Update and TIM10 (IRQ25)
    (uint32_t)TIM1_TRG_COM_TIM11_IRQHandler,// 42: TIM1 Trigger and Commutation and TIM11 (IRQ26)
    (uint32_t)TIM1_CC_IRQHandler,           // 43: TIM1 Capture Compare (IRQ27)
    (uint32_t)TIM2_IRQHandler,              // 44: TIM2 (IRQ28)
    (uint32_t)TIM3_IRQHandler,              // 45: TIM3 (IRQ29)
    (uint32_t)TIM4_IRQHandler,              // 46: TIM4 (IRQ30)
    (uint32_t)I2C1_EV_IRQHandler,           // 47: I2C1 Event (IRQ31)
    (uint32_t)I2C1_ER_IRQHandler,           // 48: I2C1 Error (IRQ32)
    (uint32_t)I2C2_EV_IRQHandler,           // 49: I2C2 Event (IRQ33)
    (uint32_t)I2C2_ER_IRQHandler,           // 50: I2C2 Error (IRQ34)
    (uint32_t)SPI1_IRQHandler,              // 51: SPI1 (IRQ35)
    (uint32_t)SPI2_IRQHandler,              // 52: SPI2 (IRQ36)
    (uint32_t)USART1_IRQHandler,            // 53: USART1 (IRQ37)
    (uint32_t)USART2_IRQHandler,            // 54: USART2 (IRQ38)
    (uint32_t)USART3_IRQHandler,            // 55: USART3 (IRQ39)
    (uint32_t)EXTI15_10_IRQHandler,         // 56: EXTI Line[15:10] (IRQ40)
    (uint32_t)RTC_Alarm_IRQHandler,         // 57: RTC Alarm (A and B) through EXTI Line (IRQ41)
    (uint32_t)OTG_FS_WKUP_IRQHandler,       // 58: USB OTG FS Wakeup through EXTI line (IRQ42)
    (uint32_t)TIM8_BRK_TIM12_IRQHandler,    // 59: TIM8 Break and TIM12 (IRQ43)
    (uint32_t)TIM8_UP_TIM13_IRQHandler,     // 60: TIM8 Update and TIM13 (IRQ44)
    (uint32_t)TIM8_TRG_COM_TIM14_IRQHandler,// 61: TIM8 Trigger and Commutation and TIM14 (IRQ45)
    (uint32_t)TIM8_CC_IRQHandler,           // 62: TIM8 Capture Compare (IRQ46)
    (uint32_t)DMA1_Stream7_IRQHandler,      // 63: DMA1 Stream7 (IRQ47)
    (uint32_t)FSMC_IRQHandler,              // 64: FSMC (IRQ48)
    (uint32_t)SDIO_IRQHandler,              // 65: SDIO (IRQ49)
    (uint32_t)TIM5_IRQHandler,              // 66: TIM5 (IRQ50)
    (uint32_t)SPI3_IRQHandler,              // 67: SPI3 (IRQ51)
    (uint32_t)UART4_IRQHandler,             // 68: UART4 (IRQ52)
    (uint32_t)UART5_IRQHandler,             // 69: UART5 (IRQ53)
    (uint32_t)TIM6_DAC_IRQHandler,          // 70: TIM6 and DAC1&2 underrun errors (IRQ54)
    (uint32_t)TIM7_IRQHandler,              // 71: TIM7 (IRQ55)
    (uint32_t)DMA2_Stream0_IRQHandler,      // 72: DMA2 Stream0 (IRQ56)
    (uint32_t)DMA2_Stream1_IRQHandler,      // 73: DMA2 Stream1 (IRQ57)
    (uint32_t)DMA2_Stream2_IRQHandler,      // 74: DMA2 Stream2 (IRQ58)
    (uint32_t)DMA2_Stream3_IRQHandler,      // 75: DMA2 Stream3 (IRQ59)
    (uint32_t)DMA2_Stream4_IRQHandler,      // 76: DMA2 Stream4 (IRQ60)
    (uint32_t)ETH_IRQHandler,               // 77: Ethernet (IRQ61)
    (uint32_t)ETH_WKUP_IRQHandler,          // 78: Ethernet Wakeup through EXTI line (IRQ62)
    (uint32_t)CAN2_TX_IRQHandler,           // 79: CAN2 TX (IRQ63)
    (uint32_t)CAN2_RX0_IRQHandler,          // 80: CAN2 RX0 (IRQ64)
    (uint32_t)CAN2_RX1_IRQHandler,          // 81: CAN2 RX1 (IRQ65)
    (uint32_t)CAN2_SCE_IRQHandler,          // 82: CAN2 SCE (IRQ66)
    (uint32_t)OTG_FS_IRQHandler,            // 83: USB OTG FS (IRQ67)
    (uint32_t)DMA2_Stream5_IRQHandler,      // 84: DMA2 Stream5 (IRQ68)
    (uint32_t)DMA2_Stream6_IRQHandler,      // 85: DMA2 Stream6 (IRQ69)
    (uint32_t)DMA2_Stream7_IRQHandler,      // 86: DMA2 Stream7 (IRQ70)
    (uint32_t)USART6_IRQHandler,            // 87: USART6 (IRQ71)
    (uint32_t)I2C3_EV_IRQHandler,           // 88: I2C3 Event (IRQ72)
    (uint32_t)I2C3_ER_IRQHandler,           // 89: I2C3 Error (IRQ73)
    (uint32_t)OTG_HS_EP1_OUT_IRQHandler,    // 90: USB OTG HS End Point 1 Out (IRQ74)
    (uint32_t)OTG_HS_EP1_IN_IRQHandler,     // 91: USB OTG HS End Point 1 In (IRQ75)
    (uint32_t)OTG_HS_WKUP_IRQHandler,       // 92: USB OTG HS Wakeup through EXTI (IRQ76)
    (uint32_t)OTG_HS_IRQHandler,            // 93: USB OTG HS (IRQ77)
    (uint32_t)DCMI_IRQHandler,              // 94: DCMI (IRQ78)
    (uint32_t)CRYP_IRQHandler,              // 95: CRYP (IRQ79)
    (uint32_t)HASH_RNG_IRQHandler,          // 96: Hash and RNG (IRQ80)
    (uint32_t)FPU_IRQHandler                // 97: FPU (IRQ81)
};

void Default_Handler(void) {
    while(1);
}

// This is where we start!
void Reset_Handler(void) {
   		
	// Copy .data from flash to RAM
    extern uint32_t _sdata, _edata, _sidata;
    uint32_t *src = &_sidata;  // Source in flash
    uint32_t *dst = &_sdata;   // Destination in RAM
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    
    // Zero .bss
    extern uint32_t _sbss, _ebss;
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }
	
    // Jump to main
    extern int main(void);
    main();
    
    // If main returns, hang here
    while(1);
}

