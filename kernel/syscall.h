#ifndef SYSCALL_H
#define SYSCALL_H

#include <stdint.h>
#include <stddef.h>
#include "scheduler.h"
#include "memory.h"
#include "message_queue.h"

#define SCB_ICSR 				(*((volatile uint32_t *)0xE000ED04))
#define SYS_YIELD				0
#define SYS_SLEEP				1
#define SYS_GET_TASK_ID			2
#define SYS_LED_CONTROL			3
#define SYS_TICKS				4
#define SYS_CONTEXT_SWITCHES	5
#define SYS_TASK_TICKS			6
#define SYS_MALLOC				7
#define SYS_FREE				8
#define SYS_GET_HEAP_STATS		9
#define SYS_GET_TASK_COUNT		10
#define SYS_ADD_TASK			11
#define SYS_GET_TASK_NAME_BY_ID 12
#define SYS_SEND_MESSAGE		13
#define SYS_RECEIVE_MESSAGE		14

#define QUEUE_DEFAULT   		1

// System call functions (what tasks will call)
void sys_yield(void);
void sys_sleep(uint32_t ms);
uint8_t sys_get_task_id(void);
uint32_t sys_ticks(void);
uint32_t sys_context_switches(void);
uint32_t sys_task_ticks(uint8_t task_id);
void sys_get_heap_stats(heap_stats_t* stats);
void sys_free(void *ptr);
void* sys_malloc(size_t size);
uint8_t sys_get_task_count(void);
void sys_add_task(void (*task_func)(void), uint32_t stack_size, const char* task_name, uint8_t priority);
void sys_get_task_name_by_id(uint8_t id, char* buffer);

// SVC Handler
void SVC_Handler(void);

#endif