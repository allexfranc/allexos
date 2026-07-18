#include <stdint.h>
#include "nvic.h"
#include "board_config.h"

// --- Register Definitions ---
// The SCB_AIRCR is used to set priority grouping.
#define SCB_AIRCR      (*((volatile uint32_t *)0xE000ED0C))
// The System Handler Priority Registers (SHPRs) are a contiguous block of
// 12 bytes. We can access them as a byte array for clean, safe access.
#define SCB_SHPR_BASE  ((volatile uint8_t *)0xE000ED18)

// --- Exception Priority Register Indices ---
// The configurable system exceptions have fixed indices into the SHPR byte array.
#define SVC_PRIO_IDX      7
#define PENDSV_PRIO_IDX   10
#define SYSTICK_PRIO_IDX  11

// --- OS Priority Level Definitions ---
// Calculate the lowest possible priority based on the number of bits for this chip.
// If NVIC_PRIO_BITS = 4, MIN_PRIORITY = 15.
// If NVIC_PRIO_BITS = 3, MIN_PRIORITY = 7.
#define MIN_PRIORITY      ((1 << NVIC_PRIO_BITS) - 1) //MIN_PRIORITY is inverted, meaning priority 15 is the lowest, 0 is highest

// Now define the OS priorities relative to the calculated maximum.
#define OS_PRIO_SVCALL    4                     // A fixed high priority.
#define OS_PRIO_PENDSV    MIN_PRIORITY          // Guaranteed to be the lowest.
#define OS_PRIO_SYSTICK   MIN_PRIORITY    // Second-to-lowest. -> Changed to lowest, so SysTick does not interrupt PendSV

// Nested Vectored Interrupt Controller (NVIC)
#define NVIC_ISER_BASE  ((volatile uint32_t *)0xE000E100) // Interrupt Set-Enable Registers
#define NVIC_ICER_BASE  ((volatile uint32_t *)0xE000E180) // Interrupt Clear-Enable Registers
#define NVIC_ISPR_BASE  ((volatile uint32_t *)0xE000E200) // Interrupt Set-Pending Registers
#define NVIC_ICPR_BASE  ((volatile uint32_t *)0xE000E280) // Interrupt Clear-Pending Registers
#define NVIC_IPR_BASE   ((volatile uint8_t *)0xE000E400)  // Interrupt Priority Registers (byte-accessible)

void nvic_init(void) {
    // --- 1. Set Priority Grouping ---
    // We want all available priority bits to be for preemption.
    // The formula for this is (7 - NVIC_PRIO_BITS).
    const uint32_t prigroup = 7 - NVIC_PRIO_BITS;
    SCB_AIRCR = (0x05FAUL << 16) | (prigroup << 8); // FIX: Added UL suffix for safety

    // --- 2. Set Core Exception Priorities ---
    // The priority value (0-15) must be shifted into the most significant
    // bits of the 8-bit hardware priority register.
    // Manufacturers uses a subset of these 8 bits, STM uses 4 and TivaC uses 3 for example
    // when you set, they must be aligned to the right, i.e. MSB aligned.
    const uint8_t prio_shift = (8 - NVIC_PRIO_BITS);

    // Calculate the final 8-bit value for each priority
    uint8_t svcall_prio  = (uint8_t)(OS_PRIO_SVCALL << prio_shift);
    uint8_t pendsv_prio  = (uint8_t)(OS_PRIO_PENDSV << prio_shift);
    uint8_t systick_prio = (uint8_t)(OS_PRIO_SYSTICK << prio_shift);

    // Write each value directly to its byte location.
    SCB_SHPR_BASE[SVC_PRIO_IDX]     = svcall_prio;
    SCB_SHPR_BASE[PENDSV_PRIO_IDX]  = pendsv_prio;
    SCB_SHPR_BASE[SYSTICK_PRIO_IDX] = systick_prio;
}

void nvic_enable_irq(uint8_t irq_number, uint8_t priority){
	nvic_set_priority(irq_number, priority);
    NVIC_ISER_BASE[irq_number / 32] = (1 << (irq_number % 32));
}

void nvic_disable_irq(uint8_t irq_number){
	NVIC_ICER_BASE[irq_number / 32] = (1 << (irq_number % 32));
}

void nvic_set_pending_irq(uint8_t irq_number){
	NVIC_ISPR_BASE[irq_number/32] = (1 << (irq_number%32));
}

void nvic_clear_pending_irq(uint8_t irq_number){
	NVIC_ICPR_BASE[irq_number/32] = (1 << (irq_number%32));
}

 // Change without disable/enable
void nvic_set_priority(uint8_t irq_number, uint8_t priority){
	const uint8_t prio_shift = (8 - NVIC_PRIO_BITS);
    NVIC_IPR_BASE[irq_number] = (uint8_t)(priority << prio_shift);
} 
