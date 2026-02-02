#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>
#include <board_config.h>

#define MAX_TASKS			OS_MAX_TASKS
#define TASK_WAIT_FOREVER   (uint32_t)0xFFFFFFFF

typedef enum {
	TASK_READY,
	TASK_RUNNING,
	TASK_SLEEPING,
	TASK_BLOCKED_ON_IPC
}task_state_t;

typedef enum {
    PRIORITY_CRITICAL = 0,
    PRIORITY_HIGH = 1,
    PRIORITY_MEDIUM = 2,
    PRIORITY_LOW = 3,
    PRIORITY_IDLE = 4,
	NUM_PRIORITIES = 5
} os_priority_t;

typedef struct task task_t;

void idle_task(void);

void scheduler_init(void);
void scheduler_start(void);
task_t* scheduler_add_task(void (*task_func)(void), uint32_t stack_size, const char* task_name, os_priority_t priority);
#if CHIP_HAS_FAST_RAM == 1
	task_t* scheduler_add_fast_task(void (*task_func)(void), uint32_t stack_size, const char* task_name, os_priority_t priority);
#endif

// Handlers for interrupts
void PendSV_Handler(void);
void SysTick_Handler(void);

// Kernel services
void scheduler_task_sleep_ms(uint32_t sleep_ms);
void scheduler_yield(void);
void scheduler_set_PendSV_reset_countdown();
void scheduler_force_task_ready(task_t* task);
void scheduler_get_task_name_by_id(uint8_t id, char* buffer);
void scheduler_wake_task(task_t* task);
void scheduler_wake_task_no_interrupts(task_t* task);
uint8_t scheduler_get_current_task_id(void);
task_t* scheduler_get_current_task(void);
os_priority_t scheduler_get_task_priority(task_t* task);
os_priority_t scheduler_get_current_task_priority(void);
task_t* scheduler_get_next_task(task_t* task);
task_t *scheduler_get_prev_task(task_t *task);
void scheduler_set_next_task(task_t* current, task_t* next);
void scheduler_set_prev_task(task_t* current, task_t* prev);
void scheduler_set_blocked_state(task_t* task);

//Monitor
uint32_t scheduler_get_system_ticks(void);
uint32_t scheduler_get_context_switches(void);
uint8_t scheduler_get_task_count(void);
uint32_t scheduler_get_task_ticks(uint8_t task_id);

/* 
 * Internal kernel functions - must be called with interrupts disabled.
 * These are used by kernel components (mutex, IPC) that already manage interrupts.
 */
void scheduler_boost_priority(task_t* task, os_priority_t new_priority);
void scheduler_restore_priority(task_t* task);
void scheduler_block_current(uint32_t wake_time);



#endif