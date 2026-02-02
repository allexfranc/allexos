#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <stdint.h>
#include "scheduler.h"
#include "memory.h"

typedef struct {
	uint8_t from_task_id; 	// 1 byte
	uint8_t to_task_id; 	// 1 byte
	uint8_t type; 			// 1 byte
	uint8_t id;				// 1 byte
	uint8_t data[12];		// 12 bytes
}message_t;					// 16 bytes total

typedef struct message_queue message_queue_t;

void message_queue_init(message_queue_t* queue_obj, message_t* buffer, uint8_t buffer_size);
uint8_t message_queue_send_blocking(message_queue_t* queue_obj, message_t* message);
uint8_t message_queue_receive_blocking(message_queue_t* queue_obj, message_t* message);

#endif