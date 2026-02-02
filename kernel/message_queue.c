#include <stdint.h>
#include "message_queue.h"
#include "scheduler.h"

typedef struct message_queue{
    message_t* buffer;
	uint8_t buffer_size;
    uint8_t head;
    uint8_t tail;
    task_t* waiting_receivers;
    task_t* waiting_senders;
} message_queue_t;

// Functions
static void insert_sender_priority(message_queue_t* queue, task_t* task_to_insert);
static void insert_receiver_priority(message_queue_t* queue, task_t* task_to_insert);
static inline void wake_receiver_if_waiting(message_queue_t* queue_obj);
static inline void wake_sender_if_waiting(message_queue_t* queue_obj);

void message_queue_init(message_queue_t* queue_obj, message_t* buffer, uint8_t buffer_size){
	queue_obj->buffer = buffer;
	queue_obj->buffer_size = buffer_size;
	queue_obj->head = 0;
	queue_obj->tail = 0;
	queue_obj->waiting_receivers = NULL;
	queue_obj->waiting_senders = NULL;
}

uint8_t message_queue_send_blocking(message_queue_t* queue_obj, message_t* message){
	__asm volatile("cpsid i");
	if((queue_obj->tail + 1) % queue_obj->buffer_size != queue_obj->head){ // buffer not full

		queue_obj->buffer[queue_obj->tail] = *message;

		queue_obj->tail = (queue_obj->tail + 1)%queue_obj->buffer_size;

		wake_receiver_if_waiting(queue_obj);

		__asm volatile("cpsie i");
		return 0;
	}

	else{ // buffer is full
		task_t* current_task = scheduler_get_current_task();
		
		insert_sender_priority(queue_obj, current_task);

		scheduler_block_current(TASK_WAIT_FOREVER); //task goes to sleep after interrupts are reenabled!
		__asm volatile ("cpsie i");

		__asm volatile("cpsid i");
		    
		// waken by receiver!
		queue_obj->buffer[queue_obj->tail] = *message;

		queue_obj->tail = (queue_obj->tail + 1)%queue_obj->buffer_size;

		wake_receiver_if_waiting(queue_obj);

		__asm volatile("cpsie i");
		return 0;
	}
}

uint8_t message_queue_receive_blocking(message_queue_t* queue_obj, message_t* message_dest){
	__asm volatile("cpsid i");
	// queue is empty, must block!
	if(queue_obj->head == queue_obj->tail){
		task_t* current_task = scheduler_get_current_task();
		insert_receiver_priority(queue_obj, current_task);
		scheduler_block_current(TASK_WAIT_FOREVER);
		__asm volatile ("cpsie i");

		__asm volatile("cpsid i");
		*message_dest = queue_obj->buffer[queue_obj->head];
		queue_obj->head = (queue_obj->head + 1) % queue_obj->buffer_size;
		wake_sender_if_waiting(queue_obj);
		__asm volatile("cpsie i");
		return 0;
	}
	else{
	// consume the message, wake sender if any waiting
		*message_dest = queue_obj->buffer[queue_obj->head];
		queue_obj->head = (queue_obj->head + 1) % queue_obj->buffer_size;
		wake_sender_if_waiting(queue_obj);
		__asm volatile("cpsie i");
		return 0;
	}
}

void insert_sender_priority(message_queue_t* queue, task_t* task_to_insert){
	os_priority_t insert_priority = scheduler_get_task_priority(task_to_insert);
	//Clear the task_to_insert
	scheduler_set_next_task(task_to_insert, NULL);
	scheduler_set_prev_task(task_to_insert, NULL);

	if(queue->waiting_senders == NULL){
		queue->waiting_senders = task_to_insert;
		return;
	}

	//HEAD
	task_t* head_task = queue->waiting_senders;
	if(insert_priority < scheduler_get_task_priority(head_task)){
		scheduler_set_next_task(task_to_insert, head_task);
		scheduler_set_prev_task(head_task, task_to_insert);
		queue->waiting_senders = task_to_insert;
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

void insert_receiver_priority(message_queue_t* queue, task_t* task_to_insert){
	os_priority_t insert_priority = scheduler_get_task_priority(task_to_insert);
	//Clear the task_to_insert
	scheduler_set_next_task(task_to_insert, NULL);
	scheduler_set_prev_task(task_to_insert, NULL);

	if(queue->waiting_receivers == NULL){
		queue->waiting_receivers = task_to_insert;
		return;
	}

	//HEAD
	task_t* head_task = queue->waiting_receivers;
	if(insert_priority < scheduler_get_task_priority(head_task)){
		scheduler_set_next_task(task_to_insert, head_task);
		scheduler_set_prev_task(head_task, task_to_insert);
		queue->waiting_receivers = task_to_insert;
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

static inline void wake_receiver_if_waiting(message_queue_t* queue_obj) {
    task_t* task_receiver = queue_obj->waiting_receivers;
    if(task_receiver){
        task_t* new_receiver = scheduler_get_next_task(task_receiver);
        if (new_receiver != NULL) {
            scheduler_set_prev_task(new_receiver, NULL); 
        }
        queue_obj->waiting_receivers = new_receiver;
        scheduler_set_next_task(task_receiver, NULL);
        scheduler_set_prev_task(task_receiver, NULL);
        
        scheduler_wake_task_no_interrupts(task_receiver);
        scheduler_set_PendSV_reset_countdown();
    }
}

static inline void wake_sender_if_waiting(message_queue_t* queue_obj){
	task_t* task_sender = queue_obj->waiting_senders;
    if(task_sender){
        task_t* new_sender = scheduler_get_next_task(task_sender);
        if (new_sender != NULL) {
            scheduler_set_prev_task(new_sender, NULL); 
        }
        queue_obj->waiting_senders = new_sender;
        scheduler_set_next_task(task_sender, NULL);
        scheduler_set_prev_task(task_sender, NULL);
        
        scheduler_wake_task_no_interrupts(task_sender);
        scheduler_set_PendSV_reset_countdown();
    }
}
