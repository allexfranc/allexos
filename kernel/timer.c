#include <stddef.h>
#include "timer.h"
#include "allexos_config.h"
#include "scheduler.h"
#include "semaphore.h"
#include "allexos_config.h"

static timer_t* active_timers_list = NULL;
static semaphore_t tick_signal_semaphore;

void timer_init(timer_t* timer, uint32_t period_ms, timer_callback_t callback, void* arg, uint8_t is_periodic){
	if (timer == NULL) {
        return; // Out of memory, return NULL
    }

	uint32_t ticks = (period_ms * OS_TICK_RATE_HZ) / 1000;
    if (ticks == 0 && period_ms > 0) {
		ticks = 1;
	}
	
	timer->period_tick_number =ticks;
	timer->is_periodic = is_periodic;
	timer->is_active = 0;
	timer->expiration_tick = 0;
	timer->callback_function = callback;
	timer->callback_arg = arg;
	timer->next = NULL;
}

static void insert_sorted(timer_t* timer){
	if (active_timers_list == NULL){
		active_timers_list = timer;
		return;
	}
	
	timer_t* current = active_timers_list;	
	timer_t* previous = NULL;
	while(current != NULL){
		if(timer->expiration_tick < current->expiration_tick){
			if(previous != NULL){
				previous->next = timer;
			}
			else{
				active_timers_list = timer;
			}
			timer->next = current;
			return;
		}
		previous = current;
		current = current->next;
	}
	
	previous->next = timer;
}

static void remove_from_active_list(timer_t* timer_to_remove){
	if(timer_to_remove == NULL){
		return;
	}
	
	timer_t* previous = NULL;
	timer_t* current = active_timers_list;
	
	while(current != NULL){
		if(current == timer_to_remove){
			if(previous == NULL){ //HEAD
				active_timers_list = current->next;
			}
			else{
				previous->next = current->next;
			}
			timer_to_remove->is_active = 0;
			timer_to_remove->next = NULL;
			return;
		}
		previous = current;
		current = current->next;
	}
}


void timer_start(timer_t* timer_to_start){
	if(timer_to_start == NULL){
		return;
	}
	
	__asm volatile ("cpsid i");

	if(timer_to_start->is_active){
		remove_from_active_list(timer_to_start);
	}
	
	timer_to_start->expiration_tick = scheduler_get_system_ticks() + timer_to_start->period_tick_number;
	timer_to_start->is_active = 1;
	timer_to_start->next = NULL;
	
	
	insert_sorted(timer_to_start);
	__asm volatile ("cpsie i");

}

void timer_stop(timer_t* timer_to_stop){
	if(timer_to_stop == NULL){
		return;
	}
	
	__asm volatile ("cpsid i");
	if(timer_to_stop->is_active){
		remove_from_active_list(timer_to_stop);
		timer_to_stop->is_active = 0;
	}
	__asm volatile ("cpsie i");
}

void timer_reset(timer_t* timer){
	timer_start(timer);
}

void timer_task(void){
	while(1){
		// task auto block!
		semaphore_acquire(&tick_signal_semaphore);

		__asm volatile ("cpsid i");
		while(active_timers_list != NULL && active_timers_list->expiration_tick <= scheduler_get_system_ticks()){
			// Unlink!
			timer_t* expired_timer = active_timers_list;
			active_timers_list = expired_timer->next;
			expired_timer->next = NULL;
			__asm volatile ("cpsie i");
			
			expired_timer->callback_function(expired_timer->callback_arg);
			
			__asm volatile ("cpsid i");
			if(expired_timer->is_periodic){
				// Reinsert in the list!
				expired_timer->expiration_tick += expired_timer->period_tick_number;
				insert_sorted(expired_timer);
			}
			else{
				// Inactive and out of the list!
				expired_timer->is_active = 0;
			}
		}	
		__asm volatile ("cpsie i");

	}
}

void timer_service_init(void){
	//initialize the semaphore
	//add the timer task/daemon to the scheduler
	semaphore_init(&tick_signal_semaphore, SEM_BUSY, 1);
	scheduler_add_task(timer_task, 1024, "TimerTask", PRIORITY_CRITICAL);
}

void timer_service_tick_signal(void){
	// this is the function the Systick will call to unblock the semaphore,
	// but the systick does not now that the timer uses a semaphore, it simply calls this function;
	// this function then unblocks the semaphore!
	if(semaphore_release_from_isr(&tick_signal_semaphore) == 0){
		scheduler_set_PendSV_reset_countdown();
	}
}