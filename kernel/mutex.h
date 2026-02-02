#ifndef MUTEX_H
#define MUTEX_H

#include<stdint.h>
#include "scheduler.h"

/**
 * @file mutex.h
 * @brief Priority Inheritance Mutex Implementation
 *
 * --------------------------------------------------------------------------
 * ! ! ! CRITICAL DESIGN WARNING ! ! !
 * --------------------------------------------------------------------------
 *
 * This mutex implementation correctly handles priority inversion
 * for a single mutex, using a priority inheritance protocol.
 *
 * However, it does **NOT** support **NESTED MUTEXES** (i.e., a task
 * attempting to lock a new mutex while already holding one or more
 * other mutexes).
 *
 * This design trade-off is made to reduce complexity and ensure
 * robustness for the most common use cases.
 *
 * **VIOLATING THIS DESIGN RULE** (by locking nested mutexes) will
 * result in undefined behavior and will re-introduce priority
 * inversion, as the task's priority will be restored prematurely
 * on the first unlock. ;)
 *
 * --------------------------------------------------------------------------
 */

typedef struct wait_node wait_node_t;

typedef struct {
	task_t* owner;
	uint8_t original_priority;
	task_t* waiters;
	uint8_t recursive_count;
} mutex_t;

// API functions
void mutex_init(mutex_t* mtx);
int mutex_lock(mutex_t* mtx);
int mutex_unlock(mutex_t* mtx);

#endif