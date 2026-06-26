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
FIRMWARE_BIN   := firmware.bin
FLASH_ADDRESS  := 0x08000000

# --- Configuration (Read from user config files) ---
# Read the target board name from the main config file.
HASH := \#
TARGET_BOARD := $(shell grep '^$(HASH)define TARGET_BOARD' config/allexos_config.h | awk '{print $$3}')
BOARD_DIR    := bsp/$(TARGET_BOARD)

# Get hardware facts from the board's BSP. This is now simple and reliable.
RAM_SIZE   		:= $(shell grep '^$(HASH)define CHIP_RAM_SIZE' $(BOARD_DIR)/board_config.h | awk '{print $$3}')
FLASH_SIZE 		:= $(shell grep '^$(HASH)define CHIP_FLASH_SIZE' $(BOARD_DIR)/board_config.h | awk '{print $$3}')
STACK_SIZE 		:= $(shell grep '^$(HASH)define OS_MSP_STACK_SIZE' config/allexos_config.h | awk '{print $$3}')
USE_FPU			:= $(shell grep '^$(HASH)define OS_USE_FPU' config/allexos_config.h | awk '{print $$3}')
HAS_FAST_RAM := $(shell grep '^$(HASH)define CHIP_HAS_FAST_RAM' $(BOARD_DIR)/board_config.h | awk '{print $$3}')

# --- Source Files & Paths ---
SRC_DIRS     = kernel port/cortex-m drivers tasks $(BOARD_DIR)
INCLUDE_DIRS = config $(SRC_DIRS) $(LIBOPENCM3_DIR)/include

SRCS  = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
SRCS += main.c
OBJS  = $(SRCS:.c=.o)


# --- Flags ---
INCLUDES = $(foreach dir,$(INCLUDE_DIRS),-I$(dir))
CFLAGS   = -mcpu=cortex-m4 -mthumb -nostdlib -g -Wall $(INCLUDES) -DSTM32F4
LDFLAGS	 =

ifeq ($(USE_FPU), 1)
    FPU_FLAGS = -mfloat-abi=hard -mfpu=fpv4-sp-d16
    CFLAGS   += $(FPU_FLAGS)
    LDFLAGS  += $(FPU_FLAGS)
endif

ifeq ($(HAS_FAST_RAM), 1)
    # This board has fast RAM. Get its size.
    FAST_RAM_SIZE := $(shell grep '^$(HASH)define CHIP_FAST_RAM_SIZE' $(BOARD_DIR)/board_config.h | awk '{print $$3}')
    LDFLAGS += -Wl,--defsym=FAST_RAM_LENGTH=$(FAST_RAM_SIZE)
endif

# Pass the parsed values to the linker.
LDFLAGS += -Wl,--defsym=FLASH_LENGTH=$(FLASH_SIZE)
LDFLAGS += -Wl,--defsym=RAM_LENGTH=$(RAM_SIZE)
LDFLAGS += -Wl,--defsym=__stack_size__=$(STACK_SIZE)
LDFLAGS += -L$(LIBOPENCM3_DIR)/lib
LDFLAGS += -lopencm3_stm32f4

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
	@echo "RAM_SIZE: $(RAM_SIZE)"
	@echo "FAST_RAM_SIZE: $(FAST_RAM_SIZE)"
	@echo "FLASH_SIZE: $(FLASH_SIZE)"
	@echo "STACK_SIZE: $(STACK_SIZE)"
