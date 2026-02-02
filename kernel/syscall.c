#include "syscall.h"


static uint8_t get_svs_number(uint32_t* stack){
	  // 1. Get the saved PC from the stack frame. 
    //    It holds the address of the instruction AFTER the SVC call.
    uint8_t* pc = (uint8_t*)stack[6];

    // 2. The SVC instruction is 2 bytes long. To find the start of the
    //    instruction, we must look 2 bytes before the saved PC. The first
    //    byte at that location is the immediate value.
	
	return pc[-2];
}

void SVC_Handler(void){	
	// Get current task's stack (was in PSP)
	uint32_t* psp_stack;
	__asm volatile ("MRS %0, psp" : "=r" (psp_stack));
	
	uint8_t svc_num = get_svs_number(psp_stack);
	
	switch(svc_num) {
		case SYS_YIELD:
			// Just trigger a context switch
            scheduler_yield();  // Trigger PendSV
			break;
		
		case SYS_SLEEP:
			scheduler_task_sleep_ms(psp_stack[0]);
			scheduler_yield();
			break;
		
		case SYS_GET_TASK_ID:
			//This is how we pass the return value without calling return, 
			//ie, we are returning from an exception
			psp_stack[0] = scheduler_get_current_task_id(); 
            break;
 
		case SYS_TICKS:
			psp_stack[0] = scheduler_get_system_ticks();
			break;
			
		case SYS_CONTEXT_SWITCHES:
			psp_stack[0] = scheduler_get_context_switches();
			break;
		
		case SYS_TASK_TICKS:
			uint8_t task_id = psp_stack[0];
			psp_stack[0] = scheduler_get_task_ticks(task_id);
			break;
			
		case SYS_MALLOC:
			size_t size = psp_stack[0];
			psp_stack[0] = (uint32_t)memory_alloc(size);
			break;
			
		case SYS_FREE:
			void* ptr = (void*)psp_stack[0];
			memory_free(ptr);
			break;
			
		case SYS_GET_HEAP_STATS:
			heap_stats_t* user_stats = (heap_stats_t*)psp_stack[0];
			heap_stats_t stats = memory_get_stats();
			*user_stats = stats;
			break;
			
		case SYS_GET_TASK_COUNT:
			psp_stack[0] = scheduler_get_task_count();
			break;
		
		case SYS_ADD_TASK:
			scheduler_add_task((void (*)(void))psp_stack[0], psp_stack[1], (const char*)psp_stack[2], (uint8_t)psp_stack[3]);
			break;
			
		case SYS_GET_TASK_NAME_BY_ID:
			uint8_t id = psp_stack[0];
			char* buffer = (char*)psp_stack[1];
			scheduler_get_task_name_by_id(id, buffer);
			break;
	}
}

void sys_yield(void){
	__asm volatile ("SVC #0");
}

// Just remember: output comes first, input comes second!!!
void sys_sleep(uint32_t ms){
	 __asm volatile (
		"MOV r0, %0    \n"  	// Put ms parameter in R0
		"SVC #1        \n"  	// Trigger system call #1
		:                   	// No outputs
		: "r"(ms)          		// Input: ms
		: "r0"             		// We're modifying R0
	);
}

uint8_t sys_get_task_id(void) {
    uint32_t result;
    
    __asm volatile (
        "SVC #2        \n"
        "MOV %0, r0    \n"  // Explicitly copy R0 to result
        : "=r"(result)
        :
        : "r0"
    );
    
    return (uint8_t)result;
}

void sys_led_control(uint8_t led, uint8_t state){
	 __asm volatile (
		"MOV r0, %0    \n"  		// LED number in R0
		"MOV r1, %1    \n" 			// State in R1
		"SVC #3        \n"  		// Trigger system call #3
		:                   		// No outputs
		: "r"(led), "r"(state)  	// Inputs
		: "r0", "r1"           		// We're modifying R0, R1
	);
}

uint32_t sys_ticks(void){
	uint32_t result;
	
	__asm volatile(
		"SVC #4			\n"
		"MOV %0, r0		\n"
		: "=r" (result)
		:
		: "r0"
	);
	
	return result;
}

uint32_t sys_context_switches(void){
	uint32_t result;
	
	__asm volatile(
		"SVC #5			\n"
		"MOV %0, r0		\n"
		: "=r" (result)
		:
		: "r0"
	);
	
	return result;
}

uint32_t sys_task_ticks(uint8_t task_id){
    register uint32_t r0 __asm__("r0") = task_id;
    register uint32_t result __asm__("r0");
    
    __asm volatile(
        "SVC #6"
        : "=r" (result)
        : "r" (r0)
    );
    
    return result;
}

void* sys_malloc(size_t size){
	void* result;
	
	__asm volatile (
		"MOV r0, %1		\n"
		"SVC #7			\n"
		"MOV %0, r0		\n"
		:"=r"(result)
		:"r"(size)
		:"r0"
	);

	return result;
}

void sys_free(void *ptr){
	__asm volatile(
		"MOV r0, %0		\n"
		"SVC #8			\n"
		: 
		: "r"(ptr)
		: "r0"
	);
}

void sys_get_heap_stats(heap_stats_t* stats){
	__asm volatile(
		"MOV r0, %0		\n"
		"SVC #9			\n"
		: 
		: "r"(stats)
		: "r0"
	);
}

uint8_t sys_get_task_count(void){
	uint8_t result;
	__asm volatile(
		"SVC #10		\n"
		"MOV %0, r0		\n"
		
		: "=r"(result)
		: 
		: "r0"
	);
	return result;
}

void sys_add_task(void (*task_func)(void), uint32_t stack_size, const char* task_name, uint8_t priority){
	__asm volatile(
		"MOV r0, %0		\n"
		"MOV r1, %1 	\n"
		"MOV r2, %2 	\n"
		"MOV r3, %3		\n"
		"SVC #11		\n"
		:
		: "r"(task_func), "r"(stack_size), "r"(task_name), "r"(priority)
		: "r0", "r1", "r2", "r3"
	);
}

void sys_get_task_name_by_id(uint8_t id, char* buffer){
	__asm volatile(
		"MOV r0, %0			\n"
		"MOV r1, %1 		\n"
		"SVC #12			\n"
		:
		:"r"(id), "r"(buffer)
		:"r0", "r1"
	);
}
