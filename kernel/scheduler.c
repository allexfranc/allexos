#include <stddef.h>
#include "scheduler.h"
#include "timer.h"
#include "memory.h"
#include "allexos_config.h"
#include "board_config.h"

// FPU Support -------------------------------
#if (OS_USE_FPU == 1 && CHIP_HAS_FPU == 0)
	#error "FPU support is enabled in allexos_config.h, but the target board lacks an FPU."
#endif

#define FPU_ENABLE (OS_USE_FPU && CHIP_HAS_FPU)
//---------------------------------------------

// SCB register for PendSV
#define SCB_ICSR   	(*((volatile uint32_t *)0xE000ED04))
#define CPACR		(*((volatile uint32_t *)0xE000ED88))
#define FPCCR 		(*((volatile uint32_t *)0xE000EF34))
#define SCB_CCR     (*((volatile uint32_t *)0xE000ED14))

typedef struct task{
	uint32_t* stack_pointer;
	uint8_t id;
	uint8_t name[16];
	task_state_t state;
	os_priority_t priority;
	os_priority_t base_priority;
	uint32_t wake_tick;
	uint32_t run_ticks;
	struct task* next;
	struct task* prev;
};

// ready list, sleeping list
static task_t* ready_list_heads[NUM_PRIORITIES];
static task_t* ready_list_tails[NUM_PRIORITIES];
static uint32_t ready_bitmap = 0;
static task_t* sleeping_blocked_list_head = NULL;
static task_t* overflow_sleeping_blocked_list_head = NULL;

//Scheduler info
static uint32_t system_ticks = 0;
static uint8_t scheduler_countdown = OS_SCHEDULER_QUANTUM_MS;
static uint32_t context_switches = 0;

//Helper
static uint8_t task_counter = 0;
static task_t* current_task;
static task_t idle_task_tcb;
static task_t* task_lookup_table[MAX_TASKS];

static void insert_task_to_ready_list(task_t* task_to_add){
	if(task_to_add == NULL) return;
	
	os_priority_t priority = task_to_add->priority;
	task_to_add->next = NULL;
	task_to_add->prev = NULL;
	
	if(ready_list_tails[priority] == NULL){
		ready_list_tails[priority] = task_to_add;
		ready_list_heads[priority] = task_to_add;
	}
	else{
		ready_list_tails[priority]->next = task_to_add;
		task_to_add->prev = ready_list_tails[priority];
		ready_list_tails[priority] = task_to_add;
	}
	
	ready_bitmap |= (1 << priority);
}

void swap_sleeping_list_on_overflow(void){
	sleeping_blocked_list_head = overflow_sleeping_blocked_list_head;
	overflow_sleeping_blocked_list_head = NULL;
}

void scheduler_set_PendSV_reset_countdown(){
	scheduler_countdown = OS_SCHEDULER_QUANTUM_MS;
	SCB_ICSR = (1 << 28);  // Set PendSV
}

void SysTick_Handler(void) {
	system_ticks++;
	timer_service_tick_signal();
	
	// Count ticks for current running task
	if(current_task->state == TASK_RUNNING){
			current_task->run_ticks++;
	}
		
	if (system_ticks == 0) {
        swap_sleeping_list_on_overflow();
    }

	if(sleeping_blocked_list_head != NULL && sleeping_blocked_list_head->wake_tick <= system_ticks){
		//Theres a task to be woken!
		//Send PendSV, there the task will be woken, and a context change will be done
		//Reset the counter for the task
		scheduler_set_PendSV_reset_countdown();
	} else if(--scheduler_countdown == 0){ //10 to 30 times more efficient than using sytem_ticks%10 == 0
		scheduler_set_PendSV_reset_countdown();
	}
}

// Initialize a task stack
static uint32_t* init_stack(uint32_t* stack_base, uint32_t stack_size, void (*handler)(void)) {
    uint32_t* sp = &stack_base[stack_size/sizeof(uint32_t)];
    sp = (uint32_t*)((uint32_t)sp & ~0x7); // Align 8 bytes

    // HW Frame
    *(--sp) = 0x01000000;             // xPSR
    *(--sp) = (uint32_t)handler;      // PC
    *(--sp) = 0xFFFFFFFD;             // LR (Hardware Return)
    *(--sp) = 0; // R12
    *(--sp) = 0; // R3
    *(--sp) = 0; // R2
    *(--sp) = 0; // R1
    *(--sp) = 0; // R0

    // SW Frame (FPU)
    #if FPU_ENABLE
        for(int i=0; i<16; i++) *(--sp) = 0; 
    #endif

    // SW Frame (Core + LR)
    *(--sp) = 0xFFFFFFFD;
    
    *(--sp) = 0; // R11
    *(--sp) = 0; // R10
    *(--sp) = 0; // R9
    *(--sp) = 0; // R8
    *(--sp) = 0; // R7
    *(--sp) = 0; // R6
    *(--sp) = 0; // R5
    *(--sp) = 0; // R4

    return sp;
}

void scheduler_init(void) {
	//Init Idle
	void *task_stack = memory_alloc(OS_MIN_STACK_SIZE); // Small stack for idle, remember interrupts pushes registers to the stack too!
	
	idle_task_tcb.stack_pointer = init_stack((uint32_t*)task_stack, OS_MIN_STACK_SIZE, idle_task);
	idle_task_tcb.id = task_counter; // Should be zero
	idle_task_tcb.state = TASK_READY;
	idle_task_tcb.priority = PRIORITY_IDLE;
	idle_task_tcb.base_priority = PRIORITY_IDLE;
	idle_task_tcb.wake_tick = 0;
	idle_task_tcb.run_ticks = 0;
	idle_task_tcb.next = NULL;
	idle_task_tcb.prev = NULL;
	
	uint8_t* src = "Idle";
	uint8_t* dst = idle_task_tcb.name;
	while(*src){
		*dst++ = *src++;
	}
	*dst = '\0';

	task_lookup_table[idle_task_tcb.id] = &idle_task_tcb;
	current_task = &idle_task_tcb;
	task_counter++;
}

// task_func is a pointer to a function that returns void and takes no parameters
// ASSUMES DISABLED INTERRUPTS!
task_t* scheduler_add_task(void (*task_func)(void), uint32_t stack_size, const char* task_name, os_priority_t priority){
	
	if(task_counter>MAX_TASKS){
		return NULL;
	}
	
	if (stack_size < OS_MIN_STACK_SIZE) {
		stack_size = OS_MIN_STACK_SIZE; //Ensures minimum size
	}
	stack_size = (stack_size + 3) & ~3; //assures its a multiple of 4 =0, always ends in 00
	void *task_stack = memory_alloc(stack_size);
	if(task_stack == NULL){
		return NULL;
	}
	
	task_t *new_task = (task_t*)memory_alloc(sizeof(task_t));
	if(new_task == NULL){
		memory_free(task_stack);
		return NULL;
	}
	
	new_task->id = task_counter;
	new_task->stack_pointer = init_stack((uint32_t*)task_stack, stack_size, task_func);
	new_task->state = TASK_READY;
	new_task->priority = priority;
	new_task->base_priority = priority;
	new_task->wake_tick = 0;
	new_task->run_ticks = 0;
	
	uint8_t i;
	for (i = 0; i < (sizeof(new_task->name) - 1) && task_name[i] != '\0'; i++) {
		new_task->name[i] = task_name[i];
	}
	// Always add the null terminator
	new_task->name[i] = '\0';
	
	__asm volatile ("cpsid i");
	
	insert_task_to_ready_list(new_task);
	
	task_lookup_table[new_task->id] = new_task;
	
	task_counter++;

	return new_task;
}

#if CHIP_HAS_FAST_RAM == 1
	task_t* scheduler_add_fast_task(void (*task_func)(void), uint32_t stack_size, const char* task_name, os_priority_t priority){
			if(task_counter>MAX_TASKS){
			return NULL;
		}
		
		if (stack_size < OS_MIN_STACK_SIZE) {
			stack_size = OS_MIN_STACK_SIZE; //Ensures minimum size
		}
		stack_size = (stack_size + 3) & ~3; //assures its a multiple of 4 =0, always ends in 00
		void *task_stack = fast_memory_alloc(stack_size);
		if(task_stack == NULL){
			return NULL;
		}
		
		task_t *new_task = (task_t*)fast_memory_alloc(sizeof(task_t));
		if(new_task == NULL){
			fast_memory_free(task_stack);
			return NULL;
		}
		
		new_task->id = task_counter;
		new_task->stack_pointer = init_stack((uint32_t*)task_stack, stack_size, task_func);
		new_task->state = TASK_READY;
		new_task->priority = priority;
		new_task->base_priority = priority;
		new_task->wake_tick = 0;
		new_task->run_ticks = 0;
		
		uint8_t i;
		for (i = 0; i < (sizeof(new_task->name) - 1) && task_name[i] != '\0'; i++) {
			new_task->name[i] = task_name[i];
		}
		// Always add the null terminator
		new_task->name[i] = '\0';
		
		__asm volatile ("cpsid i");
		
		insert_task_to_ready_list(new_task);
		
		task_lookup_table[new_task->id] = new_task;
		
		task_counter++;
		__asm volatile ("cpsie i");

		return new_task;
	}
#endif

void scheduler_start(void) {
	#if FPU_ENABLE
		// 1. Enable 8-byte stack alignment on exception entry.
		// This is the robust hardware fix for the stack alignment problem.
		SCB_CCR |= (1 << 9); // Set STKALIGN bit

		// 2. Enable FPU access by enabling coprocessors 10 and 11.
		CPACR |= (0xF << 20);

		// 3. Enable lazy stacking in hardware.
		FPCCR |= (1 << 31) | (1 << 30); // Set ASPEN and LSPEN bits

		// 4. Use memory barriers to ensure all settings are applied
		// before the scheduler proceeds.
		__asm volatile ("dsb");
		__asm volatile ("isb");
	#endif
	
	__asm volatile ("cpsid i");

    // Set initial PSP
    __asm volatile ("MSR psp, %0" : : "r" (idle_task_tcb.stack_pointer));
    
    // Use PSP for thread mode
    uint32_t control = 2;
    __asm volatile ("MSR control, %0" : : "r" (control));
    __asm volatile ("ISB");
    
    // Enable interrupts
    __asm volatile ("cpsie i");
	
	SCB_ICSR = (1 << 28);  // Set PendSV
    
    while(1);
}
static task_t* get_highest_priority_task(void){
	__asm volatile ("cpsid i");
	os_priority_t highest_priority = __builtin_ctz(ready_bitmap);
	
	task_t* task_to_run = ready_list_heads[highest_priority];
	
	ready_list_heads[highest_priority] = task_to_run->next;
	
	if(ready_list_heads[highest_priority] == NULL){
		ready_list_tails[highest_priority] = NULL;
		ready_bitmap &= ~(1 << highest_priority);
	}
	else{
		ready_list_heads[highest_priority]->prev = NULL;
	}
	
	task_to_run->next = NULL;
	task_to_run->prev = NULL;
	__asm volatile ("cpsie i");
	return task_to_run;
}

task_t* switch_task(void){
	
	if(current_task->state == TASK_RUNNING){
		current_task->state = TASK_READY;
		insert_task_to_ready_list(current_task);
	}
	
	context_switches++;
	task_t* next_task;

	if(ready_bitmap == 0){
		next_task = &idle_task_tcb;
	}
	else{
		next_task = get_highest_priority_task();	
	}
		
	next_task->state = TASK_RUNNING;
	return next_task;
}

static void process_wake_ups(void){
	while(sleeping_blocked_list_head != NULL && sleeping_blocked_list_head->wake_tick <= system_ticks){
		task_t* task_to_wake = sleeping_blocked_list_head;
		sleeping_blocked_list_head = sleeping_blocked_list_head->next;
		if(sleeping_blocked_list_head != NULL){
			sleeping_blocked_list_head->prev = NULL;
		}
		task_to_wake->state = TASK_READY;
		task_to_wake->wake_tick = 0;
		
		insert_task_to_ready_list(task_to_wake); // Fairness: just woke, go to the end of the queue
	}
}

// PendSV does the actual switch
__attribute__((naked))
void PendSV_Handler(void) {
    #if FPU_ENABLE
         __asm volatile(
            "mrs r0, psp                 \n"
            "isb                         \n"
            
            // Save FPU (S16-S31)
            "vstmdb r0!, {s16-s31}       \n"

            // Save Core (R4-R11) and LR (FPU state)
            "stmdb r0!, {r4-r11, lr}     \n" 

            // --- Context switch ---
            "ldr r1, =current_task       \n"
            "ldr r1, [r1]                \n"
            "str r0, [r1]                \n"

            "cpsid i                     \n"
            "push {lr}                   \n"
            "bl process_wake_ups         \n"
            "bl switch_task              \n"
            "pop {lr}                    \n"
            "cpsie i                     \n"

            "ldr r1, =current_task       \n"
            "str r0, [r1]                \n"
            // -------------------------

            "ldr r0, [r0]                \n"

            // Restore Core e LR
            "ldmia r0!, {r4-r11, lr}     \n" 
            
            // Restore FPU
            "vldmia r0!, {s16-s31}       \n"
            
            "msr psp, r0                 \n"
            "isb                         \n"
            
            "bx lr                       \n" 
        );
    #else
       __asm volatile(
            "mrs r0, psp                 \n"
            "isb                         \n"

            // Save Core (R4-R11) and LR (FPU state)
            "stmdb r0!, {r4-r11, lr}     \n" 

            // --- Context switch ---
            "ldr r1, =current_task       \n"
            "ldr r1, [r1]                \n"
            "str r0, [r1]                \n"

            "cpsid i                     \n"
            "push {lr}                   \n"
            "bl process_wake_ups         \n"
            "bl switch_task              \n"
            "pop {lr}                    \n"
            "cpsie i                     \n"

            "ldr r1, =current_task       \n"
            "str r0, [r1]                \n"
            // -------------------------

            "ldr r0, [r0]                \n"

            // Restore Core e LR
            "ldmia r0!, {r4-r11, lr}     \n" 
            
            "msr psp, r0                 \n"
            "isb                         \n"
            
            "bx lr                       \n" 
		);
    #endif
}

void scheduler_yield(void){
	// Disable interrupts to avoid race conditions!
    __asm volatile ("cpsid i");
	scheduler_set_PendSV_reset_countdown();
	__asm volatile ("cpsie i");
}

void idle_task(void) {
    while(1) {
        __asm volatile ("WFI");
    }
}

static void remove_task_from_ready_list(task_t* task_to_remove) {
	if(task_to_remove == NULL || task_to_remove->state != TASK_READY) return;
	
	os_priority_t priority = task_to_remove->priority;
	task_t* next = task_to_remove->next;
	task_t* prev = task_to_remove->prev;
	
	if(next == NULL && prev == NULL){ //only task
		ready_list_heads[priority] = NULL;
		ready_list_tails[priority] = NULL;
		ready_bitmap &= ~(1<<priority); // No tasks left for this priority, so we zero the ready_bitmap for this priority!
	} else if(next == NULL){ // tail
		prev->next = NULL;
		ready_list_tails[priority] = prev;
	} else if (prev == NULL){ //head
		next->prev = NULL;
		ready_list_heads[priority] = next;
	} else{
		prev->next = next;
		next->prev = prev;
	}
	
	task_to_remove->next = NULL;
	task_to_remove->prev = NULL;
}

static void insert_sleeping_blocked_task(task_t* task_to_insert){
	if(task_to_insert == NULL || task_to_insert->wake_tick == TASK_WAIT_FOREVER){
		return;
	}
	
	task_to_insert->next = NULL;
	task_to_insert->prev = NULL;
	
	task_t** selected_list = &sleeping_blocked_list_head;
	if(task_to_insert->wake_tick < system_ticks){
		selected_list = &overflow_sleeping_blocked_list_head;
	}

	// empty list or new head
	if (*selected_list == NULL || task_to_insert->wake_tick < (*selected_list)->wake_tick){
		task_to_insert->next = *selected_list;
		if(*selected_list != NULL){
			(*selected_list)->prev = task_to_insert;
		}
		*selected_list = task_to_insert;	
		return;
	}
	
	task_t* current = *selected_list;
	
	while(current->next != NULL && task_to_insert->wake_tick >= current->next->wake_tick){
		current = current->next;
	} // Im sure current is not null and im sure current wake tike is GE than task_to_wake, i.e., task to come comes after current!
	
	task_to_insert->prev = current;
	task_to_insert->next = current->next;
	current->next = task_to_insert;
	if(task_to_insert->next != NULL){
		task_to_insert->next->prev = task_to_insert;
	}

}

//Public, scheduler should handle interrupts!
void scheduler_task_sleep_ms(uint32_t sleep_ms){
	if (sleep_ms == 0) {
		scheduler_yield();
		return;
    }
	   // Disable interrupts to avoid race conditions!
    __asm volatile ("cpsid i");
	
	// Super weird bug, but a task taht is running is not on the READY_LIST! so yuou dont need to remove it!
	//remove_task_from_ready_list(current_task);

	uint32_t wake_tick = system_ticks + sleep_ms;
	if(wake_tick == TASK_WAIT_FOREVER){
		wake_tick--;
	}
	current_task->wake_tick = wake_tick;
	current_task->state = TASK_SLEEPING;
	insert_sleeping_blocked_task(current_task);
	
	// Set PendSV, Yield!
	scheduler_set_PendSV_reset_countdown();
	   // Enable interrupts
    __asm volatile ("cpsie i");
}

//Public, scheduler should handle interrupts!
void scheduler_wake_task(task_t* task_to_wake){
	if (task_to_wake == NULL 
		|| (task_to_wake->state != TASK_BLOCKED_ON_IPC && task_to_wake->state != TASK_SLEEPING)){
		return;
	}
	
	__asm volatile ("cpsid i");
	
	if(task_to_wake->prev != NULL || task_to_wake == sleeping_blocked_list_head || task_to_wake == overflow_sleeping_blocked_list_head){
		task_t* next = task_to_wake->next;
		task_t* prev = task_to_wake->prev;
		
		if(task_to_wake == sleeping_blocked_list_head){
			sleeping_blocked_list_head = next;
		} else if(task_to_wake == overflow_sleeping_blocked_list_head){
			overflow_sleeping_blocked_list_head = next;
		} else{
			prev->next = next;
		}
		
		if(next != NULL){
			next->prev = prev;
		}
		
	}	

	task_to_wake->next = NULL;
	task_to_wake->prev = NULL;
	task_to_wake->state = TASK_READY;
	task_to_wake->wake_tick = 0;
	
	//Case where the task is not in the sleeping list, blocked forever!
	insert_task_to_ready_list(task_to_wake);
	
	__asm volatile ("cpsie i");  // Re-enable interrupts
}

//Public, scheduler should handle interrupts!
void scheduler_wake_task_no_interrupts(task_t* task_to_wake){
	if (task_to_wake == NULL 
		|| (task_to_wake->state != TASK_BLOCKED_ON_IPC && task_to_wake->state != TASK_SLEEPING)){
		return;
	}	
	
	if(task_to_wake->prev != NULL || task_to_wake == sleeping_blocked_list_head || task_to_wake == overflow_sleeping_blocked_list_head){
		task_t* next = task_to_wake->next;
		task_t* prev = task_to_wake->prev;
		
		if(task_to_wake == sleeping_blocked_list_head){
			sleeping_blocked_list_head = next;
		} else if(task_to_wake == overflow_sleeping_blocked_list_head){
			overflow_sleeping_blocked_list_head = next;
		} else{
			prev->next = next;
		}
		
		if(next != NULL){
			next->prev = prev;
		}
		
	}	

	task_to_wake->next = NULL;
	task_to_wake->prev = NULL;
	task_to_wake->state = TASK_READY;
	task_to_wake->wake_tick = 0;
	
	//Case where the task is not in the sleeping list, blocked forever!
	insert_task_to_ready_list(task_to_wake);
}

//This assumes the caller blocked interruptions before the call!
//This is called only by the KERNEL!
void scheduler_block_current(uint32_t wake_time){
	
	// Super weird bu	g, but a task taht is running is not on the READY_LIST! so yuou dont need to remove it!
	//remove_task_from_ready_list(current_task);

	if(wake_time == TASK_WAIT_FOREVER){
		current_task->wake_tick = TASK_WAIT_FOREVER;
	}
	else{
		uint32_t wake_tick = system_ticks + wake_time;
		if(wake_tick == TASK_WAIT_FOREVER){
			wake_tick--;
		}				
		current_task->wake_tick = wake_tick;
		insert_sleeping_blocked_task(current_task);
	}
	current_task->state = TASK_BLOCKED_ON_IPC;
	scheduler_set_PendSV_reset_countdown(); // Set PendSV, Yield!
}

//This assumes the caller blocked interruptions before the call!
//This is called only by the KERNEL!
void scheduler_boost_priority(task_t* task, os_priority_t new_priority){
	if (task == NULL) return;
	
	if(new_priority < task->priority){
		if (task->state == TASK_READY)
		{
			remove_task_from_ready_list(task);
			task->priority = new_priority;
			insert_task_to_ready_list(task);
		}else{
			task->priority = new_priority;
		}
	}
}

//This assumes the caller blocked interruptions before the call!
//This is called only by the KERNEL!
void scheduler_restore_priority(task_t* task){
	if (task == NULL) return;
	
	if(task->priority != task->base_priority){
		if (task->state == TASK_READY) {
			remove_task_from_ready_list(task);
			task->priority = task->base_priority;
			insert_task_to_ready_list(task);	
		}
		else{
			task->priority = task->base_priority;
		}
	}
}

// Getters and Setters
uint32_t scheduler_get_system_ticks(void){
	return system_ticks;
}

uint32_t scheduler_get_context_switches(void) {
    return context_switches;
}

uint8_t scheduler_get_current_task_id(void){
	return current_task->id;
}

uint32_t scheduler_get_task_ticks(uint8_t task_id){
	if(task_id >= task_counter || task_lookup_table[task_id]==NULL){
		return 0;
	}
	return task_lookup_table[task_id]->run_ticks;
}

uint8_t scheduler_get_task_count(void){
	return task_counter;
}

void scheduler_get_task_name_by_id(uint8_t id, char* buffer){	
	if(id>=task_counter || task_lookup_table[id]==NULL){
		buffer[0] = '\0';
		return;
	}
	
	const char* src = task_lookup_table[id]->name;
    int i;
    for (i = 0; src[i] != '\0'; i++) {
        buffer[i] = src[i];
    }
    buffer[i] = '\0';
}

task_t* scheduler_get_current_task(void){
	return current_task;
}

os_priority_t scheduler_get_task_priority(task_t* task){
	return task->priority;
}

os_priority_t scheduler_get_current_task_priority(void){
	return current_task->priority;
}

task_t *scheduler_get_next_task(task_t *task)
{
	return task->next;
}

task_t *scheduler_get_prev_task(task_t *task)
{
	return task->prev;
}

void scheduler_set_next_task(task_t *current, task_t *next)
{
	current->next = next;
}

void scheduler_set_prev_task(task_t *current, task_t *prev)
{
	current->prev = prev;
}
void scheduler_set_blocked_state(task_t* task){
	if(task) {
		task->state = TASK_BLOCKED_ON_IPC;
		task->wake_tick = TASK_WAIT_FOREVER;
	}
}

void scheduler_force_task_ready(task_t* task){
    if (task == NULL) return;
    if (task->state == TASK_READY) return;
	
    task->state = TASK_READY;
    task->wake_tick = 0;
    
    insert_task_to_ready_list(task);
}
