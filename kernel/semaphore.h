#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#define SEM_FREE			1 // Use for initial_value FOR BINARY SEM!!!
#define SEM_BUSY			0 // Use for initial_value FOR BINARY SEM!!!

#include<stdint.h>
#include "scheduler.h"

typedef struct{
	uint8_t value;
	task_t* waiters;
	uint8_t max_count;
} semaphore_t;

void semaphore_init(semaphore_t* sem, uint8_t initial_value, uint8_t max_count);
int semaphore_release(semaphore_t* sem);
int semaphore_release_from_isr(semaphore_t* sem);
int semaphore_acquire(semaphore_t* sem);

#endif