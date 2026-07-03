#
# AllexOS Project Makefile
#

# Tools
CC      := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy

# --- Ext Lib e Programmer config --- #

# --- User Configuration ---
# Set these paths to match your installation, or define them in your environment.
# Example for Windows/MSYS2:

LIBOPENCM3_DIR = /Users/allexandresantos/Projects/allexos/c-libs/libopencm3
PROGRAMMER_CLI := "/Applications/STMicroelectronics/STM32Cube/STM32CubeProgrammer/STM32CubeProgrammer.app/Contents/Resources/bin/STM32_Programmer_CLI"
FIRMWARE_BIN := firmware.bin
FLASH_ADDRESS := 0x08000000
TIVAWARE_DIR = /Users/allexandresantos/Projects/tivaC/TivaWare

# --- Configuration (Read from user config files) ---
# Read the target board name from the main config file.
HASH := \#
TARGET_BOARD := $(shell grep '^$(HASH)define TARGET_BOARD' config/allexos_config.h | awk '{print $$3}')
BOARD_DIR    := bsp/$(TARGET_BOARD)

STACK_SIZE 		:= $(shell grep '^$(HASH)define OS_MSP_STACK_SIZE' config/allexos_config.h | awk '{print $$3}')
USE_FPU			:= $(shell grep '^$(HASH)define OS_USE_FPU' config/allexos_config.h | awk '{print $$3}')
USES_LIB_OPEN_CM3 := $(shell grep '^$(HASH)define OS_USES_LIB_OPEN_CM3' config/allexos_config.h | awk '{print $$3}')

# --- Source Files & Paths ---
SRC_DIRS     = kernel port/cortex-m drivers tasks $(BOARD_DIR)
INCLUDE_DIRS = config $(SRC_DIRS)

SRCS  = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
SRCS += main.c
OBJS  = $(SRCS:.c=.o)

# --- Base Flags ---
CFLAGS   = -mcpu=cortex-m4 -mthumb -nostdlib -g -Wall
LDFLAGS  = -Wl,--defsym=__stack_size__=$(STACK_SIZE)

ifeq ($(TARGET_BOARD), stm32f401_nucleo)
	CFLAGS += -DSTM32F4
	ifeq ($(USES_LIB_OPEN_CM3), 1)
        INCLUDE_DIRS += $(LIBOPENCM3_DIR)/include
        LDFLAGS      += -L$(LIBOPENCM3_DIR)/lib -lopencm3_stm32f4
    endif
endif
ifeq ($(TARGET_BOARD), stm32f407_discovery)
	CFLAGS += -DSTM32F4
	ifeq ($(USES_LIB_OPEN_CM3), 1)
        INCLUDE_DIRS += $(LIBOPENCM3_DIR)/include
        LDFLAGS      += -L$(LIBOPENCM3_DIR)/lib -lopencm3_stm32f4
    endif
endif
ifeq ($(TARGET_BOARD), tm4c123g_launchpad)
	CFLAGS += -DTARGET_IS_TM4C123_RB1 -DPART_TM4C123GH6PM
	INCLUDE_DIRS += $(TIVAWARE_DIR)
endif

INCLUDES = $(foreach dir,$(INCLUDE_DIRS),-I$(dir))
CFLAGS += $(INCLUDES)

ifeq ($(USE_FPU), 1)
    FPU_FLAGS = -mfloat-abi=hard -mfpu=fpv4-sp-d16
    CFLAGS   += $(FPU_FLAGS)
    LDFLAGS  += $(FPU_FLAGS)
endif

# --- Build Rules ---
all: firmware.bin

%.elf: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -T $(BOARD_DIR)/linker.ld -o $@ $(LDFLAGS) -Wl,-Map=firmware.map
	
%.bin: %.elf
	$(OBJCOPY) -O binary $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	find . -name "*.o" -type f -delete
	rm -f *.elf *.bin *.map

flash: all
	@echo "Flashing $(FIRMWARE_BIN) at the board"
	$(PROGRAMMER_CLI) -c port=SWD -e all -d $(FIRMWARE_BIN) $(FLASH_ADDRESS) -v
	@echo "Flashing ended"

.PHONY: all clean flash debug

debug:
	@echo "TARGET_BOARD: $(TARGET_BOARD)"
	@echo "BOARD_DIR: $(BOARD_DIR)"
	@echo "USES_LIB_OPEN: $(USES_LIB_OPEN_CM3)"
	@echo "STACK_SIZE: $(STACK_SIZE)"
	@echo "INCLUDES: $(INCLUDES)"
