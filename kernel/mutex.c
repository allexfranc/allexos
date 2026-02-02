#include "mutex.h"
#include <stddef.h>
#include "scheduler.h"

static void insert_priority(mutex_t* mtx, task_t* task_to_insert);

void mutex_init(mutex_t* mtx){
	mtx->owner = NULL;
	mtx->original_priority = 0;
	mtx->waiters = NULL;
	mtx->recursive_count = 0;
}

int mutex_lock(mutex_t* mtx){
    __asm volatile ("cpsid i");
    
    task_t* current_task = scheduler_get_current_task();
    os_priority_t current_task_priority = scheduler_get_task_priority(current_task);

    // 1: Mutex free
    if(mtx->owner == NULL){
        mtx->owner = current_task;
        mtx->original_priority = current_task_priority;
        mtx->recursive_count = 1;
        __asm volatile ("cpsie i");
        return 0; 
    }
    
    // 2: Mutex already mine (Recursive)
    if(mtx->owner == current_task){
        mtx->recursive_count++;
        __asm volatile ("cpsie i");
        return 0;
    }

    // 3: Must block, priority inheritance
    else{
        // 1. Priority inheritance (Boost the mutex owner)
        if(current_task_priority < scheduler_get_task_priority(mtx->owner)){ 
            scheduler_boost_priority(mtx->owner, current_task_priority);
        }

        // 2. Prepare the current task to sleep
        scheduler_set_blocked_state(current_task); 
    
        insert_priority(mtx, current_task);
        
        // 3. context switch
        scheduler_set_PendSV_reset_countdown();
        
        __asm volatile ("cpsie i");
        
    }   
    return 0;   
}

int mutex_unlock(mutex_t* mtx){
    __asm volatile ("cpsid i");
    
    task_t* current_task = scheduler_get_current_task();
    
    if(mtx->owner == current_task){
        
        if(--mtx->recursive_count <= 0){
            scheduler_restore_priority(current_task);

            if (mtx->waiters){
                task_t* new_owner = mtx->waiters;
                
                mtx->owner = new_owner;
                mtx->original_priority = scheduler_get_task_priority(new_owner);
                
                mtx->recursive_count = 1; 

                task_t* new_waiter = scheduler_get_next_task(new_owner);
                mtx->waiters = new_waiter;
                
                if(new_waiter){
                    scheduler_set_prev_task(new_waiter, NULL);
                }

                scheduler_set_next_task(new_owner, NULL);
                scheduler_set_prev_task(new_owner, NULL);

                scheduler_force_task_ready(new_owner);
                
                scheduler_set_PendSV_reset_countdown();
            } else {
                mtx->owner = NULL;
                mtx->original_priority = PRIORITY_IDLE;
            }

        }
        __asm volatile ("cpsie i");
        return 0;
    }
    else{
        __asm volatile ("cpsie i");
        return -1;
    }       
}

static void insert_priority(mutex_t* mtx, task_t* task_to_insert){
	os_priority_t insert_priority = scheduler_get_task_priority(task_to_insert);
	//Clear the task_to_insert
	scheduler_set_next_task(task_to_insert, NULL);
	scheduler_set_prev_task(task_to_insert, NULL);

	if(mtx->waiters == NULL){
		mtx->waiters = task_to_insert;
		return;
	}

	//HEAD
	task_t* head_task = mtx->waiters;
	if(insert_priority < scheduler_get_task_priority(head_task)){
		scheduler_set_next_task(task_to_insert, head_task);
		scheduler_set_prev_task(head_task, task_to_insert);
		mtx->waiters = task_to_insert;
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
