// startup.c - The absolute minimum to boot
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

// External Pheriferic Handlers
void ADCSeq3Handler(void)           __attribute__((weak, alias("Default_Handler")));
void GPIOF_Handler(void)            __attribute__((weak, alias("Default_Handler")));

__attribute__((section(".vectors")))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,                         // Stack pointer MSP
    (uint32_t)Reset_Handler,                    // 1: Reset
    (uint32_t)NMI_Handler,                      // 2: Non-Maskable Interrupt
    (uint32_t)HardFault_Handler,                // 3: Hard Fault
    (uint32_t)MemManage_Handler,                // 4: Memory Management Fault
    (uint32_t)BusFault_Handler,                 // 5: Bus Fault
    (uint32_t)UsageFault_Handler,               // 6: Usage Fault
    0, 0, 0, 0,                                 // 7-10: Reserved
    (uint32_t)SVC_Handler,                      // 11: Supervisor Call
    (uint32_t)DebugMon_Handler,                 // 12: Debug Monitor
    0,                                          // 13: Reserved
    (uint32_t)PendSV_Handler,                   // 14: Pendable Service
    (uint32_t)SysTick_Handler,                  // 15: System Tick Timer

    // --- Peripheral Interrupts (IRQs) ---
    (uint32_t) Default_Handler,                      // GPIO Port A
    (uint32_t) Default_Handler,                      // GPIO Port B
    (uint32_t) Default_Handler,                      // GPIO Port C
    (uint32_t) Default_Handler,                      // GPIO Port D
    (uint32_t) Default_Handler,                      // GPIO Port E
    (uint32_t) Default_Handler,                      // UART0 Rx and Tx
    (uint32_t) Default_Handler,                      // UART1 Rx and Tx
    (uint32_t) Default_Handler,                      // SSI0 Rx and Tx
    (uint32_t) Default_Handler,                      // I2C0 Master and Slave
    (uint32_t) Default_Handler,                      // PWM Fault
    (uint32_t) Default_Handler,                      // PWM Generator 0
    (uint32_t) Default_Handler,                      // PWM Generator 1
    (uint32_t) Default_Handler,                      // PWM Generator 2
    (uint32_t) Default_Handler,                      // Quadrature Encoder 0
    (uint32_t) Default_Handler,                      // ADC0 Sequence 0
    (uint32_t) Default_Handler,                      // ADC0 Sequence 1
    (uint32_t) Default_Handler,                      // ADC0 Sequence 2
    (uint32_t) ADCSeq3Handler,                       // ADC0 Sequence 3
    (uint32_t) Default_Handler,                      // Watchdog timer
    (uint32_t) Default_Handler,                      // Timer 0 subtimer A
    (uint32_t) Default_Handler,                      // Timer 0 subtimer B
    (uint32_t) Default_Handler,                      // Timer 1 subtimer A
    (uint32_t) Default_Handler,                      // Timer 1 subtimer B
    (uint32_t) Default_Handler,                      // Timer 2 subtimer A
    (uint32_t) Default_Handler,                      // Timer 2 subtimer B
    (uint32_t) Default_Handler,                      // Analog Comparator 0
    (uint32_t) Default_Handler,                      // Analog Comparator 1
    (uint32_t) Default_Handler,                      // Analog Comparator 2
    (uint32_t) Default_Handler,                      // System Control (PLL, OSC, BO)
    (uint32_t) Default_Handler,                      // FLASH Control
    (uint32_t) GPIOF_Handler,                        // GPIO Port F
    (uint32_t) Default_Handler,                      // GPIO Port G
    (uint32_t) Default_Handler,                      // GPIO Port H
    (uint32_t) Default_Handler,                      // UART2 Rx and Tx
    (uint32_t) Default_Handler,                      // SSI1 Rx and Tx
    (uint32_t) Default_Handler,                      // Timer 3 subtimer A
    (uint32_t) Default_Handler,                      // Timer 3 subtimer B
    (uint32_t) Default_Handler,                      // I2C1 Master and Slave
    (uint32_t) Default_Handler,                      // Quadrature Encoder 1
    (uint32_t) Default_Handler,                      // CAN0
    (uint32_t) Default_Handler,                      // CAN1
    0,                                      // Reserved
    0,                                      // Reserved
    (uint32_t) Default_Handler,                      // Hibernate
    (uint32_t) Default_Handler,                      // USB0
    (uint32_t) Default_Handler,                      // PWM Generator 3
    (uint32_t) Default_Handler,                      // uDMA Software Transfer
    (uint32_t) Default_Handler,                      // uDMA Error
    (uint32_t) Default_Handler,                      // ADC1 Sequence 0
    (uint32_t) Default_Handler,                      // ADC1 Sequence 1
    (uint32_t) Default_Handler,                      // ADC1 Sequence 2
    (uint32_t) Default_Handler,                      // ADC1 Sequence 3
    0,                                      // Reserved
    0,                                      // Reserved
    (uint32_t) Default_Handler,                      // GPIO Port J
    (uint32_t) Default_Handler,                      // GPIO Port K
    (uint32_t) Default_Handler,                      // GPIO Port L
    (uint32_t) Default_Handler,                      // SSI2 Rx and Tx
    (uint32_t) Default_Handler,                      // SSI3 Rx and Tx
    (uint32_t) Default_Handler,                      // UART3 Rx and Tx
    (uint32_t) Default_Handler,                      // UART4 Rx and Tx
    (uint32_t) Default_Handler,                      // UART5 Rx and Tx
    (uint32_t) Default_Handler,                      // UART6 Rx and Tx
    (uint32_t) Default_Handler,                      // UART7 Rx and Tx
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    (uint32_t) Default_Handler,                      // I2C2 Master and Slave
    (uint32_t) Default_Handler,                      // I2C3 Master and Slave
    (uint32_t) Default_Handler,                      // Timer 4 subtimer A
    (uint32_t) Default_Handler,                      // Timer 4 subtimer B
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    0,                                      // Reserved
    (uint32_t) Default_Handler,                      // Timer 5 subtimer A
    (uint32_t) Default_Handler,                      // Timer 5 subtimer B
    (uint32_t) Default_Handler,                      // Wide Timer 0 subtimer A
    (uint32_t) Default_Handler,                      // Wide Timer 0 subtimer B
    (uint32_t) Default_Handler,                      // Wide Timer 1 subtimer A
    (uint32_t) Default_Handler,                      // Wide Timer 1 subtimer B
    (uint32_t) Default_Handler,                      // Wide Timer 2 subtimer A
    (uint32_t) Default_Handler,                      // Wide Timer 2 subtimer B
    (uint32_t) Default_Handler,                      // Wide Timer 3 subtimer A
    (uint32_t) Default_Handler,                      // Wide Timer 3 subtimer B
    (uint32_t) Default_Handler,                      // Wide Timer 4 subtimer A
    (uint32_t) Default_Handler,                      // Wide Timer 4 subtimer B
    (uint32_t) Default_Handler,                      // Wide Timer 5 subtimer A
    (uint32_t) Default_Handler,                      // Wide Timer 5 subtimer B
    (uint32_t) Default_Handler,                      // FPU
    0,                                      // Reserved
    0,                                      // Reserved
    (uint32_t) Default_Handler,                      // I2C4 Master and Slave
    (uint32_t) Default_Handler,                      // I2C5 Master and Slave
    (uint32_t) Default_Handler,                      // GPIO Port M
    (uint32_t) Default_Handler,                      // GPIO Port N
    (uint32_t) Default_Handler,                      // Quadrature Encoder 2
    0,                                      // Reserved
    0,                                      // Reserved
    (uint32_t) Default_Handler,                      // GPIO Port P (Summary or P0)
    (uint32_t) Default_Handler,                      // GPIO Port P1
    (uint32_t) Default_Handler,                      // GPIO Port P2
    (uint32_t) Default_Handler,                      // GPIO Port P3
    (uint32_t) Default_Handler,                      // GPIO Port P4
    (uint32_t) Default_Handler,                      // GPIO Port P5
    (uint32_t) Default_Handler,                      // GPIO Port P6
    (uint32_t) Default_Handler,                      // GPIO Port P7
    (uint32_t) Default_Handler,                      // GPIO Port Q (Summary or Q0)
    (uint32_t) Default_Handler,                      // GPIO Port Q1
    (uint32_t) Default_Handler,                      // GPIO Port Q2
    (uint32_t) Default_Handler,                      // GPIO Port Q3
    (uint32_t) Default_Handler,                      // GPIO Port Q4
    (uint32_t) Default_Handler,                      // GPIO Port Q5
    (uint32_t) Default_Handler,                      // GPIO Port Q6
    (uint32_t) Default_Handler,                      // GPIO Port Q7
    (uint32_t) Default_Handler,                      // GPIO Port R
    (uint32_t) Default_Handler,                      // GPIO Port S
    (uint32_t) Default_Handler,                      // PWM 1 Generator 0
    (uint32_t) Default_Handler,                      // PWM 1 Generator 1
    (uint32_t) Default_Handler,                      // PWM 1 Generator 2
    (uint32_t) Default_Handler,                      // PWM 1 Generator 3
    (uint32_t) Default_Handler                       // PWM 1 Fault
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

    uint32_t *src = &_sidata;   // Source is in Flash
    uint32_t *dst = &_sdata;    // Destination is in RAM

    while(dst < &_edata){
        *dst++ = *src++;
    }

    // Zero-fill the .bss section in RAM
    extern uint32_t _sbss, _ebss;
    dst = &_sbss;
    while(dst < &_ebss){
        *dst++ = 0;
    }

    // Jump to main
    extern int main(void);
    main();
    
    // If main returns, hang here
    while(1);
}