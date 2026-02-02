#include "semaphore.h"
#include "memory.h"
#include "scheduler.h"

static void insert_priority(semaphore_t* sem, task_t* task_to_insert);

void semaphore_init(semaphore_t* sem, uint8_t initial_value, uint8_t max_count){ //should have a max count?
	sem->value = initial_value;
	sem->waiters = NULL;
	sem->max_count = max_count;
}

int semaphore_release(semaphore_t* sem){
	__asm volatile ("cpsid i");
	if(sem->waiters != NULL){
		task_t* waiting_task = sem->waiters;
		sem->waiters = scheduler_get_next_task(waiting_task);
		if (sem->waiters != NULL) {
            scheduler_set_prev_task(sem->waiters, NULL);
        }
		scheduler_wake_task_no_interrupts(waiting_task);
		scheduler_set_PendSV_reset_countdown();
	}else if(sem->value < sem->max_count){
		sem->value++;
	}
	__asm volatile ("cpsie i");
	return 0;
}

int semaphore_release_from_isr(semaphore_t* sem){
	if(sem->waiters != NULL){
		task_t* waiting_task = sem->waiters;
		sem->waiters = scheduler_get_next_task(waiting_task);
		if (sem->waiters != NULL) {
            scheduler_set_prev_task(sem->waiters, NULL);
        }
		scheduler_wake_task_no_interrupts(waiting_task);
	}else if(sem->value < sem->max_count){
		sem->value++;
	}
	return 0;
}

int semaphore_acquire(semaphore_t* sem){
	__asm volatile ("cpsid i");
	if (sem->value >= 1){ //free
		sem->value--;
		__asm volatile ("cpsie i");
		return 0;
	}else{
		insert_priority(sem, scheduler_get_current_task());

		scheduler_block_current(TASK_WAIT_FOREVER);
	}
	__asm volatile ("cpsie i");
	return 0;
}

static void insert_priority(semaphore_t* sem, task_t* task_to_insert)
{
	os_priority_t insert_priority = scheduler_get_task_priority(task_to_insert);
	//Clear the task_to_insert
	scheduler_set_next_task(task_to_insert, NULL);
	scheduler_set_prev_task(task_to_insert, NULL);

	if(sem->waiters == NULL){
		sem->waiters = task_to_insert;
		return;
	}

	//HEAD
	task_t* head_task = sem->waiters;
	if(insert_priority < scheduler_get_task_priority(head_task)){
		scheduler_set_next_task(task_to_insert, head_task);
		scheduler_set_prev_task(head_task, task_to_insert);
		sem->waiters = task_to_insert;
		return;
	}

	task_t* prev = head_task;
	task_t* current = scheduler_get_next_task(head_task);

	while(current != NULL && insert_priority >= scheduler_get_task_priority(current)){
		prev = current;
		current = scheduler_get_next_task(current);
	}

	scheduler_set_next_task(prev, task_to_insert);
	scheduler_set_prev_task(task_to_insert, prev);
	scheduler_set_next_task(task_to_insert, current);
	if(current != NULL){
		scheduler_set_prev_task(current, task_to_insert);
	}
	
}
