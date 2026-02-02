#ifndef IRQ_MAP_H
#define IRQ_MAP_H

// Interrupt Vector Table for STM32F401RE
// Source: RM0368 Reference Manual, Table 37.

#define IRQ_WWDG                0   // Window Watchdog
#define IRQ_PVD                 1   // PVD through EXTI Line detection
#define IRQ_TAMP_STAMP          2   // Tamper and TimeStamp
#define IRQ_RTC_WKUP            3   // RTC Wakeup through the EXTI line
#define IRQ_FLASH               4   // Flash global interrupt
#define IRQ_RCC                 5   // RCC global interrupt
#define IRQ_EXTI0               6   // EXTI Line0
#define IRQ_EXTI1               7   // EXTI Line1
#define IRQ_EXTI2               8   // EXTI Line2
#define IRQ_EXTI3               9   // EXTI Line3
#define IRQ_EXTI4               10  // EXTI Line4
#define IRQ_DMA1_STREAM0        11  // DMA1 Stream 0
#define IRQ_DMA1_STREAM1        12  // DMA1 Stream 1
#define IRQ_DMA1_STREAM2        13  // DMA1 Stream 2
#define IRQ_DMA1_STREAM3        14  // DMA1 Stream 3
#define IRQ_DMA1_STREAM4        15  // DMA1 Stream 4
#define IRQ_DMA1_STREAM5        16  // DMA1 Stream 5
#define IRQ_DMA1_STREAM6        17  // DMA1 Stream 6
#define IRQ_ADC                 18  // ADC1 global interrupt
// #define IRQ_CAN1_TX          19  // Not available on STM32F401
// #define IRQ_CAN1_RX0         20  // Not available on STM32F401
// #define IRQ_CAN1_RX1         21  // Not available on STM32F401
// #define IRQ_CAN1_SCE         22  // Not available on STM32F401
#define IRQ_EXTI9_5             23  // EXTI Line[9:5]
#define IRQ_TIM1_BRK_TIM9       24  // TIM1 Break and TIM9
#define IRQ_TIM1_UP_TIM10       25  // TIM1 Update and TIM10
#define IRQ_TIM1_TRG_COM_TIM11  26  // TIM1 Trigger/Commutation and TIM11
#define IRQ_TIM1_CC             27  // TIM1 Capture Compare
#define IRQ_TIM2                28  // TIM2
#define IRQ_TIM3                29  // TIM3
#define IRQ_TIM4                30  // TIM4
#define IRQ_I2C1_EV             31  // I2C1 Event
#define IRQ_I2C1_ER             32  // I2C1 Error
#define IRQ_I2C2_EV             33  // I2C2 Event
#define IRQ_I2C2_ER             34  // I2C2 Error
#define IRQ_SPI1                35  // SPI1
#define IRQ_SPI2                36  // SPI2
#define IRQ_USART1              37  // USART1
#define IRQ_USART2              38  // USART2
// #define IRQ_USART3           39  // Not available on STM32F401
#define IRQ_EXTI15_10           40  // EXTI Line[15:10]
#define IRQ_RTC_ALARM           41  // RTC Alarm (A and B) through EXTI line
#define IRQ_OTG_FS_WKUP         42  // USB OTG FS Wakeup through EXTI line
// #define IRQ_TIM8_BRK_TIM12   43  // Not available on STM32F401
// #define IRQ_TIM8_UP_TIM13    44  // Not available on STM32F401
// #define IRQ_TIM8_TRG_COM_TIM14 45 // Not available on STM32F401
// #define IRQ_TIM8_CC          46  // Not available on STM32F401
#define IRQ_DMA1_STREAM7        47  // DMA1 Stream 7
// #define IRQ_FSMC             48  // Not available on STM32F401
#define IRQ_SDIO                49  // SDIO
#define IRQ_TIM5                50  // TIM5
#define IRQ_SPI3                51  // SPI3
// #define IRQ_UART4            52  // Not available on STM32F401
// #define IRQ_UART5            53  // Not available on STM32F401
// #define IRQ_TIM6_DAC         54  // Not available on STM32F401
// #define IRQ_TIM7             55  // Not available on STM32F401
#define IRQ_DMA2_STREAM0        56  // DMA2 Stream 0
#define IRQ_DMA2_STREAM1        57  // DMA2 Stream 1
#define IRQ_DMA2_STREAM2        58  // DMA2 Stream 2
#define IRQ_DMA2_STREAM3        59  // DMA2 Stream 3
#define IRQ_DMA2_STREAM4        60  // DMA2 Stream 4
// #define IRQ_ETH              61  // Not available on STM32F401
// #define IRQ_ETH_WKUP         62  // Not available on STM32F401
// #define IRQ_CAN2_TX          63  // Not available on STM32F401
// #define IRQ_CAN2_RX0         64  // Not available on STM32F401
// #define IRQ_CAN2_RX1         65  // Not available on STM32F401
// #define IRQ_CAN2_SCE         66  // Not available on STM32F401
#define IRQ_OTG_FS              67  // USB OTG FS
#define IRQ_DMA2_STREAM5        68  // DMA2 Stream 5
#define IRQ_DMA2_STREAM6        69  // DMA2 Stream 6
#define IRQ_DMA2_STREAM7        70  // DMA2 Stream 7
#define IRQ_USART6              71  // USART6
#define IRQ_I2C3_EV             72  // I2C3 event
#define IRQ_I2C3_ER             73  // I2C3 error
// #define IRQ_OTG_HS_EP1_OUT   74  // Not available on STM32F401
// #define IRQ_OTG_HS_EP1_IN    75  // Not available on STM32F401
// #define IRQ_OTG_HS_WKUP      76  // Not available on STM32F4