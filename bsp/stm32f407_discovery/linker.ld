/* Entry Point */
ENTRY(Reset_Handler)

/* Memory Regions */
MEMORY
{
  FLASH (rx) : ORIGIN = 0x08000000, LENGTH = FLASH_LENGTH
  RAM (rwx)  : ORIGIN = 0x20000000, LENGTH = RAM_LENGTH
  FAST_RAM (rwx) : ORIGIN = 0x10000000, LENGTH = FAST_RAM_LENGTH
}

/* Define a symbol for the stack size, passed from the Makefile */
_msp_stack_size = DEFINED(__stack_size__) ? __stack_size__ : 4096; /* Default 4KB if not provided */


/* Section Definitions */
SECTIONS
{
    /* The program code and other data into FLASH */
    .text :
    {
        . = ALIGN(4);
        *(.vectors)       /* Vector table */
        *(.text*)         /* .text sections (code) */
        *(.rodata*)       /* .rodata sections (constants, strings, etc.) */
        . = ALIGN(4);
        _etext = .;       /* Define a symbol for the end of code */
    } > FLASH

    /* This is the location in Flash where the initial values for .data are stored */
    _sidata = LOADADDR(.data);

    /* Initialized data section in RAM */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;       /* Create a symbol for the start of .data */
        *(.data*)         /* .data sections */
        . = ALIGN(4);
        _edata = .;       /* Create a symbol for the end of .data */
    } > RAM AT> FLASH

    /* Uninitialized data section (zeroed out by Reset_Handler) */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;        /* Create a symbol for the start of .bss */
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;        /* Create a symbol for the end of .bss */
    } > RAM

    /* Heap section - This is the key part */
    /* It starts right after .bss and ends just before the MSP stack begins. */
    .heap (NOLOAD) :
    {
        . = ALIGN(8);     /* Heap should be 8-byte aligned for some data types */
        _heap_start = .;
        . = ORIGIN(RAM) + LENGTH(RAM) - _msp_stack_size;
        _heap_end = .;
        . = ALIGN(8);
    } > RAM
	
	.fast_heap (NOLOAD):
	{
		. = ALIGN(8);
		_fast_heap_start = .;
		. = ORIGIN(FAST_RAM) + LENGTH(FAST_RAM);
		_fast_heap_end = .;
	} > FAST_RAM

    /* Main stack pointer, grows downwards from the top of RAM */
    _estack = ORIGIN(RAM) + LENGTH(RAM);
}