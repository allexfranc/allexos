#ifndef ALLEXOS_API_H
#define ALLEXOS_API_H

/* BSP */
#include "bsp.h"
/* KERNEL */
#include "scheduler.h"
#include "syscall.h"
#include "memory.h"
#include "timer.h"
#include "message_queue.h"
#include "semaphore.h"

void allexos_init(){
	bsp_init();
	
	memory_init();
	#if CHIP_HAS_FAST_RAM == 1
		fast_memory_init();
	#endif
	
    scheduler_init();
	
	timer_service_init();
}

void allexos_add_task(void (*task_func)(void), uint32_t stack_size, const char* task_name, os_priority_t priority){
	scheduler_add_task(task_func, stack_size, task_name, priority);
}

#if CHIP_HAS_FAST_RAM == 1	
	void allexos_add_fast_task(void (*task_func)(void), uint32_t stack_size, const char* task_name, os_priority_t priority){
		scheduler_add_fast_task(task_func, stack_size, task_name, priority);
	}
#endif	

void allexos_start(){
	scheduler_start();
}

#endif