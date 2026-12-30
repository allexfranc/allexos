#include "memory.h"

extern uint32_t _heap_start;
extern uint32_t _heap_end;

typedef struct block{
	size_t size;
	int free;
	struct block *next;
	struct block *prev;
} block_t;

block_t* free_list_head = NULL; //Explicit free list design, logical layout

static void free_list_insert(block_t* block_to_insert){
	if(block_to_insert == NULL) return;
	
	block_to_insert->next = free_list_head;
	block_to_insert->prev = NULL;
	
	if(free_list_head){
		free_list_head->prev = block_to_insert;
	}
	
	free_list_head = block_to_insert;
}

static void free_list_remove(block_t* block_to_remove){
	if(block_to_remove == NULL)	return;	
	
	//Head
	if(block_to_remove->prev == NULL){
		free_list_head = block_to_remove->next;
		if (free_list_head) {
		    free_list_head->prev = NULL;
        }
		block_to_remove->next = NULL;
	}
	else{ // Not the Head
		block_to_remove->prev->next = block_to_remove->next;
		if(block_to_remove->next){
			block_to_remove->next->prev = block_to_remove->prev;
		}
		block_to_remove->prev = NULL;
		block_to_remove->next = NULL;
	}
}

void memory_init(void){
	block_t *block = (block_t*) &_heap_start;
	block->size = (uint32_t)&_heap_end - (uint32_t)&_heap_start;
	block->size = block->size & ~7;
	block->free = 1;
	block->next = NULL;
	block->prev = NULL;
	size_t* footer = (size_t*)((char*)block + block->size - sizeof(size_t));
	*footer = block->size;
	
	free_list_insert(block);
}

void *memory_alloc(size_t size){
	__asm volatile ("cpsid i");

	size_t footer_size = sizeof(size_t);
	size_t header_size = sizeof(block_t);
	uint32_t header_footer_size = (header_size + footer_size + 7) & ~7; //Align 8 ARM required
	block_t *current = free_list_head;
	uint8_t min_block_size = 16;
	
	while(current != NULL){
		if(current->size >= size + header_footer_size){
			//Found it!
			break;
		}
		current = current->next;
	}
	
	if (current==NULL){
		__asm volatile ("cpsie i");
		return NULL;
	}
	
	free_list_remove(current);
	
	
	if(current->size - size - header_footer_size < header_footer_size + min_block_size){
		current->free = 0;
		
		size_t* footer = (size_t*)( (char*)current + current->size - footer_size); //write at the end of the block
		*footer = current->size;
		
		__asm volatile ("cpsie i");
		return (void*)(current + 1);
	} //Don't split it, return whole since it's small!
	

	block_t* new_free = (block_t*)((char*)current + header_footer_size + size); //Address of the new_free
	new_free->size = current->size - size - header_footer_size;
	new_free->free = 1;
	size_t* new_footer = (size_t*)( (char*)new_free + new_free->size - footer_size); //write at the end of the block
	*new_footer = new_free->size;
	
	free_list_insert(new_free);
	
	current->free = 0;
	current->size = size + header_footer_size;
	size_t* footer = (size_t*)( (char*)current + current->size - footer_size);
	*footer = current->size;
	
	__asm volatile ("cpsie i");
	return (void*)(current+1);
}

void memory_free(void *ptr){
	if(!ptr) return;
	
	__asm volatile ("cpsid i");

	size_t footer_size = sizeof(size_t);
	// Receives a pointer to the memory space, need to retrieve the header
	block_t* block = ((block_t*)ptr) - 1;
	block->free = 1;
	
	block_t* next_block = (block_t*)((char*)block + block->size);
	size_t* prev_block_size_ptr = (size_t*)((char*)block - footer_size);
	size_t prev_size = *prev_block_size_ptr; 
	block_t* prev_block = (block_t*)((char*)block - prev_size);
	
	//This prevents a bad pointer edge case!
	uint8_t is_next_block_free = ((void*)next_block < (void*)&_heap_end) && next_block->free == 1;
	uint8_t is_prev_block_free = ((void*)prev_block >= (void*)&_heap_start) && prev_block->free == 1;
	
	if(is_next_block_free && is_prev_block_free){
		free_list_remove(prev_block);
		free_list_remove(next_block);
		prev_block->size += block->size + next_block->size;
		size_t* footer = (size_t*)((char*)prev_block + prev_block->size - footer_size);
		*footer = prev_block->size;
		free_list_insert(prev_block);
	} else if(is_next_block_free){
		free_list_remove(next_block);
		block->size += next_block->size;
		size_t* footer = (size_t*)((char*)block + block->size - footer_size);
		*footer = block->size;
		free_list_insert(block);
	} else if(is_prev_block_free){
		free_list_remove(prev_block);
		prev_block->size += block->size;
		size_t* footer = (size_t*)((char*)prev_block + prev_block->size - footer_size);
		*footer = prev_block->size;
		free_list_insert(prev_block);
	} else{
		free_list_insert(block);
	}
	
	__asm volatile ("cpsie i");
}

uint32_t memory_total_size(void){
	return (uint32_t)&_heap_end - (uint32_t)&_heap_start;
}

uint32_t memory_used_size(void){
	uint32_t used_size = 0;
    block_t* current_block = (block_t*)&_heap_start;
	
    while ((void*)current_block < (void*)&_heap_end && current_block->size > 0) {
		if(current_block->free == 0){
			used_size += current_block->size;
		}
		current_block = (block_t*)((char*)current_block + current_block->size);
	}
	
	return used_size;
}

uint32_t memory_largest_free_block(void){
	
	uint32_t largest = 0;
	block_t* current_block = (block_t*)&_heap_start;
	
	while((void*)current_block < (void*)&_heap_end && current_block->size > 0){
		if(current_block->free == 1 && current_block->size > largest){
			largest = current_block->size;
		}
		current_block = (block_t*)((char*)current_block + current_block->size);
	}
	
	return largest;
}

uint32_t memory_fragmentation_percentage(void){
	uint32_t total_free = memory_total_size() - memory_used_size();
	if(total_free == 0){
		return 0;
	}
	
	uint32_t largest_free = memory_largest_free_block();
	if(largest_free == total_free){
		return 0;
	}
	
	uint32_t fragmentation = 100 - (largest_free * 100 / total_free);
	return fragmentation;
}

void memory_num_free_used_blocks(uint32_t *free, uint32_t *used){
	*free = 0;
	*used = 0;
	block_t* current_block = (block_t*)&_heap_start;
	
	while((void*)current_block < (void*)&_heap_end && current_block->size > 0){
		if(current_block->free==0){
			*used += 1;
		}
		else{
			*free += 1;
		}
		current_block = (block_t*)((char*)current_block + current_block->size);
	}
	
}

heap_stats_t memory_get_stats(void){
	uint32_t num_free, num_used;
	memory_num_free_used_blocks(&num_free, &num_used);
	
	heap_stats_t stats;
	stats.total_size = memory_total_size();
	stats.used_size = memory_used_size();
	stats.free_size = stats.total_size - stats.used_size;
	stats.largest_free_block = memory_largest_free_block();
	stats.num_free_blocks = num_free;
	stats.num_used_blocks = num_used;
	stats.fragmentation = memory_fragmentation_percentage();

	return stats;
}

/*----------------------- FAST MEMORY -----------------------*/
#if CHIP_HAS_FAST_RAM == 1
	extern uint32_t _fast_heap_start;
	extern uint32_t _fast_heap_end;

	// A separate free list head for the fast memory pool
	static block_t* fast_free_list_head = NULL;

	// Helper functions replicated for the fast memory free list
	static void fast_free_list_insert(block_t* block_to_insert){
		if(block_to_insert == NULL) return;
		
		block_to_insert->next = fast_free_list_head;
		block_to_insert->prev = NULL;
		
		if(fast_free_list_head){
			fast_free_list_head->prev = block_to_insert;
		}
		
		fast_free_list_head = block_to_insert;
	}

	static void fast_free_list_remove(block_t* block_to_remove){
		if(block_to_remove == NULL)	return;	
		
		if(block_to_remove->prev == NULL){ // Head of the list
			fast_free_list_head = block_to_remove->next;
			if (fast_free_list_head) {
				fast_free_list_head->prev = NULL;
			}
			block_to_remove->next = NULL;
		}
		else{ // Not the head
			block_to_remove->prev->next = block_to_remove->next;
			if(block_to_remove->next){
				block_to_remove->next->prev = block_to_remove->prev;
			}
			block_to_remove->prev = NULL;
			block_to_remove->next = NULL;
		}
	}

	void fast_memory_init(void){
		block_t *block = (block_t*) &_fast_heap_start;
		block->size = (uint32_t)&_fast_heap_end - (uint32_t)&_fast_heap_start;
		block->free = 1;
		block->next = NULL;
		block->prev = NULL;
		size_t* footer = (size_t*)((char*)block + block->size - sizeof(size_t));
		*footer = block->size;
		
		fast_free_list_insert(block);
	}

	void *fast_memory_alloc(size_t size){
		__asm volatile ("cpsid i");

		size_t footer_size = sizeof(size_t);
		size_t header_size = sizeof(block_t);
		uint32_t header_footer_size = header_size + footer_size;
		block_t *current = fast_free_list_head;
		uint8_t min_block_size = 16;
		
		while(current != NULL){
			if(current->size >= size + header_footer_size){
				break; // Found a suitable block
			}
			current = current->next;
		}
		
		if (current == NULL){
			__asm volatile ("cpsie i");
			return NULL; // No block found
		}
		
		fast_free_list_remove(current);
		
		// If the remaining space is too small to be a new block, just return the whole thing
		if(current->size - size - header_footer_size < header_footer_size + min_block_size){
			current->free = 0;
			size_t* footer = (size_t*)((char*)current + current->size - footer_size);
			*footer = current->size;
			
			__asm volatile ("cpsie i");
			return (void*)(current + 1);
		}
		
		// Split the block
		block_t* new_free = (block_t*)((char*)current + header_footer_size + size);
		new_free->size = current->size - size - header_footer_size;
		new_free->free = 1;
		size_t* new_footer = (size_t*)((char*)new_free + new_free->size - footer_size);
		*new_footer = new_free->size;
		
		fast_free_list_insert(new_free);
		
		current->free = 0;
		current->size = size + header_footer_size;
		size_t* footer = (size_t*)((char*)current + current->size - footer_size);
		*footer = current->size;
		
		__asm volatile ("cpsie i");
		return (void*)(current + 1);
	}

	void fast_memory_free(void *ptr){
		if(!ptr) return;
		
		__asm volatile ("cpsid i");

		size_t footer_size = sizeof(size_t);
		
		block_t* block = ((block_t*)ptr) - 1;
		block->free = 1;
		
		block_t* next_block = (block_t*)((char*)block + block->size);
		size_t* prev_block_size_ptr = (size_t*)((char*)block - footer_size);
		size_t prev_size = *prev_block_size_ptr;
		block_t* prev_block = (block_t*)((char*)block - prev_size);
		
		// Boundary checks against the fast heap
		uint8_t is_next_block_free = ((void*)next_block < (void*)&_fast_heap_end) && next_block->free == 1;
		uint8_t is_prev_block_free = ((void*)prev_block >= (void*)&_fast_heap_start) && prev_block->free == 1;
		
		if(is_next_block_free && is_prev_block_free){
			fast_free_list_remove(prev_block);
			fast_free_list_remove(next_block);
			prev_block->size += block->size + next_block->size;
			size_t* footer = (size_t*)((char*)prev_block + prev_block->size - footer_size);
			*footer = prev_block->size;
			fast_free_list_insert(prev_block);
		} else if(is_next_block_free){
			fast_free_list_remove(next_block);
			block->size += next_block->size;
			size_t* footer = (size_t*)((char*)block + block->size - footer_size);
			*footer = block->size;
			fast_free_list_insert(block);
		} else if(is_prev_block_free){
			fast_free_list_remove(prev_block);
			prev_block->size += block->size;
			size_t* footer = (size_t*)((char*)prev_block + prev_block->size - footer_size);
			*footer = prev_block->size;
			fast_free_list_insert(prev_block);
		} else{
			fast_free_list_insert(block);
		}
		
		__asm volatile ("cpsie i");
	}

	uint32_t fast_memory_total_size(void){
		return (uint32_t)&_fast_heap_end - (uint32_t)&_fast_heap_start;
	}

	uint32_t fast_memory_used_size(void){
		uint32_t used_size = 0;
		block_t* current_block = (block_t*)&_fast_heap_start;
		
		while ((void*)current_block < (void*)&_fast_heap_end && current_block->size > 0) {
			if(current_block->free == 0){
				used_size += current_block->size;
			}
			current_block = (block_t*)((char*)current_block + current_block->size);
		}
		
		return used_size;
	}

	uint32_t fast_memory_largest_free_block(void){
		uint32_t largest = 0;
		block_t* current_block = (block_t*)&_fast_heap_start;
		
		while((void*)current_block < (void*)&_fast_heap_end && current_block->size > 0){
			if(current_block->free == 1 && current_block->size > largest){
				largest = current_block->size;
			}
			current_block = (block_t*)((char*)current_block + current_block->size);
		}
		
		return largest;
	}

	uint32_t fast_memory_fragmentation_percentage(void){
		uint32_t total_free = fast_memory_total_size() - fast_memory_used_size();
		if(total_free == 0){
			return 0;
		}
		
		uint32_t largest_free = fast_memory_largest_free_block();
		if(largest_free == total_free){
			return 0;
		}
		
		uint32_t fragmentation = 100 - (largest_free * 100 / total_free);
		return fragmentation;
	}

	void fast_memory_num_free_used_blocks(uint32_t *free, uint32_t *used){
		*free = 0;
		*used = 0;
		block_t* current_block = (block_t*)&_fast_heap_start;
		
		while((void*)current_block < (void*)&_fast_heap_end && current_block->size > 0){
			if(current_block->free==0){
				*used += 1;
			}
			else{
				*free += 1;
			}
			current_block = (block_t*)((char*)current_block + current_block->size);
		}
	}

	heap_stats_t fast_memory_get_stats(void){
		uint32_t num_free, num_used;
		fast_memory_num_free_used_blocks(&num_free, &num_used);
		
		heap_stats_t stats;
		stats.total_size = fast_memory_total_size();
		stats.used_size = fast_memory_used_size();
		stats.free_size = stats.total_size - stats.used_size;
		stats.largest_free_block = fast_memory_largest_free_block();
		stats.num_free_blocks = num_free;
		stats.num_used_blocks = num_used;
		stats.fragmentation = fast_memory_fragmentation_percentage();

		return stats;
	}

#endif
