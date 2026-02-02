#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#include <stddef.h>
#include <board_config.h>

typedef struct {
	uint32_t total_size;
    uint32_t used_size;
    uint32_t free_size;
    uint32_t largest_free_block;
    uint32_t num_free_blocks;
    uint32_t num_used_blocks;
	uint32_t fragmentation;
} heap_stats_t;

void memory_init(void);
void *memory_alloc(size_t size);
void memory_free(void *ptr);
uint32_t memory_total_size(void);
uint32_t memory_used_size(void);
uint32_t memory_largest_free_block(void);
uint32_t memory_fragmentation_percentage(void);
heap_stats_t memory_get_stats(void);

#if CHIP_HAS_FAST_RAM == 1
	void fast_memory_init(void);
	void *fast_memory_alloc(size_t size);
	void fast_memory_free(void *ptr);
	uint32_t fast_memory_total_size(void);
	uint32_t fast_memory_used_size(void);
	uint32_t fast_memory_largest_free_block(void);
	uint32_t fast_memory_fragmentation_percentage(void);
	heap_stats_t fast_memory_get_stats(void);
#endif

#endif