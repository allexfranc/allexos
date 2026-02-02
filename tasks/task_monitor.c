#include <stdint.h>
#include <stddef.h>
#include "memory.h"
#include "scheduler.h"
#include "driver_uart.h"

#define MAX_MONITORED_TASKS     32

typedef struct {
    uint8_t id;
    char name[16];
    uint32_t total_ticks;
} task_metrics_t;

typedef struct {
    uint32_t sys_ticks;      // Timestamp
    uint32_t ctx_switches;   // Total
    uint8_t task_count;
    task_metrics_t tasks[MAX_MONITORED_TASKS];
} scheduler_metrics_t;


#if CHIP_HAS_FAST_RAM == 1
    typedef struct {
        heap_stats_t fast_heap;
        heap_stats_t heap;
        scheduler_metrics_t scheduler;
    } monitor_data_t;
#else
    typedef struct {
        heap_stats_t heap;
        scheduler_metrics_t scheduler;
    } monitor_data_t;
#endif

static monitor_data_t monitor_data; 

static char json_buffer[1024]; 

static void append_str(char **p, const char *s) {
    while(*s) *(*p)++ = *s++;
}

static void append_uint(char **p, uint32_t num) {
    char temp[12];
    char *t = temp;
    if (num == 0) {
        *(*p)++ = '0';
        return;
    }
    while (num > 0) {
        *t++ = (num % 10) + '0';
        num /= 10;
    }
    while (t > temp) {
        *(*p)++ = *--t;
    }
}

static void monitor_collect_scheduler_metrics(scheduler_metrics_t *scheduler_metrics) {
    scheduler_metrics->sys_ticks = scheduler_get_system_ticks();
    scheduler_metrics->ctx_switches = scheduler_get_context_switches();
    
    uint8_t count = scheduler_get_task_count();
    scheduler_metrics->task_count = (count > MAX_MONITORED_TASKS) ? MAX_MONITORED_TASKS : count;

    for (int i = 0; i < scheduler_metrics->task_count; i++) {
        scheduler_metrics->tasks[i].id = i;
        
        for(int k=0; k<16; k++) scheduler_metrics->tasks[i].name[k] = 0;
        scheduler_get_task_name_by_id(i, scheduler_metrics->tasks[i].name);

        scheduler_metrics->tasks[i].total_ticks = scheduler_get_task_ticks(i); 
    }
}

static void monitor_build_json(char *buffer) {
    char *p = buffer;

    //Memory Stats 
    append_str(&p, "{\"memory\":{");
    
    append_str(&p, "\"total_bytes\":");
    append_uint(&p, monitor_data.heap.total_size);
    
    append_str(&p, ",\"used_bytes\":");
    append_uint(&p, monitor_data.heap.used_size);
    
    append_str(&p, ",\"free_bytes\":");
    append_uint(&p, monitor_data.heap.free_size);
    
    append_str(&p, ",\"largest_free_block\":");
    append_uint(&p, monitor_data.heap.largest_free_block);
    
    append_str(&p, ",\"free_blocks_count\":");
    append_uint(&p, monitor_data.heap.num_free_blocks);
    
    append_str(&p, ",\"used_blocks_count\":");
    append_uint(&p, monitor_data.heap.num_used_blocks);
    
    append_str(&p, ",\"fragmentation_percent\":");
    append_uint(&p, monitor_data.heap.fragmentation);
    
    append_str(&p, "}");

    //Fast Memory Stats
    append_str(&p, ",\"fast_memory\":{");
    
    append_str(&p, "\"total_bytes\":");
    append_uint(&p, monitor_data.fast_heap.total_size);
    
    append_str(&p, ",\"used_bytes\":");
    append_uint(&p, monitor_data.fast_heap.used_size);
    
    append_str(&p, ",\"free_bytes\":");
    append_uint(&p, monitor_data.fast_heap.free_size);
    
    append_str(&p, ",\"largest_free_block\":");
    append_uint(&p, monitor_data.fast_heap.largest_free_block);
    
    append_str(&p, ",\"free_blocks_count\":");
    append_uint(&p, monitor_data.fast_heap.num_free_blocks);
    
    append_str(&p, ",\"used_blocks_count\":");
    append_uint(&p, monitor_data.fast_heap.num_used_blocks);
    
    append_str(&p, ",\"fragmentation_percent\":");
    append_uint(&p, monitor_data.fast_heap.fragmentation);
    
    append_str(&p, "}");

    // Scheduler Stats
    append_str(&p, ",\"scheduler\":{\"context_switches\":");
    append_uint(&p, monitor_data.scheduler.ctx_switches);
    append_str(&p, ",\"total_ticks\":");
    append_uint(&p, monitor_data.scheduler.sys_ticks);

    append_str(&p, "}");

    // Tasks List
    append_str(&p, ",\"tasks\":[");
    for(int i = 0; i < monitor_data.scheduler.task_count; i++) {
        if(i > 0) append_str(&p, ",");
        
        append_str(&p, "{\"id\":");
        append_uint(&p, monitor_data.scheduler.tasks[i].id);
        
        append_str(&p, ",\"name\":\"");
        append_str(&p, monitor_data.scheduler.tasks[i].name);
        
        append_str(&p, "\",\"ticks\":");
        append_uint(&p, monitor_data.scheduler.tasks[i].total_ticks);
        
        append_str(&p, "}");
    }
    append_str(&p, "]"); 

    append_str(&p, "}");
    append_str(&p, "\n");
    *p = 0; // Null terminator
}

void task_system_monitor(void) {
    while(1) {

        monitor_data.heap = memory_get_stats();

        #if CHIP_HAS_FAST_RAM == 1
            monitor_data.fast_heap = fast_memory_get_stats();
        #endif

        monitor_collect_scheduler_metrics(&monitor_data.scheduler);

        monitor_build_json(json_buffer);

        driver_usart_send_string(json_buffer);

        scheduler_task_sleep_ms(1000);
    }
}



