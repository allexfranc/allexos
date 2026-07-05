#
# AllexOS Project Makefile
#

# --- Tools ---
CC      := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy


# --- RTOS Paths & Sources ---
BOARD_DIR   := $(ALLEXOS_ROOT)/bsp/$(TARGET_BOARD)
OS_SRC_DIRS := $(ALLEXOS_ROOT)/kernel $(ALLEXOS_ROOT)/port/cortex-m $(BOARD_DIR)
OS_SRCS     := $(foreach dir,$(OS_SRC_DIRS),$(wildcard $(dir)/*.c))

ALL_SRCS := $(OS_SRCS) $(APP_SRCS)
OBJS     := $(ALL_SRCS:.c=.o)

# --- OS Headers & App Headers ---
OS_INCLUDE_DIRS	= $(BOARD_DIR) $(ALLEXOS_ROOT)/kernel $(ALLEXOS_ROOT)/port/cortex-m $(ALLEXOS_ROOT)/allexos_api
OS_INCLUDES		= $(foreach dir,$(OS_INCLUDE_DIRS),-I$(dir))

# --- OS Base Flags ---
OS_CFLAGS  := -mcpu=cortex-m4 -mthumb -nostdlib -g -Wall
OS_LDFLAGS := -Wl,--defsym=__stack_size__=$(STACK_SIZE)

# --- OS Base Flags & App Flags ---
CFLAGS  = $(OS_CFLAGS) $(OS_INCLUDES) $(APP_CFLAGS)
LDFLAGS = $(OS_LDFLAGS) $(APP_LDFLAGS)


# --- FPU Configuration ---
ifeq ($(USE_FPU), 1)
    FPU_FLAGS = -mfloat-abi=hard -mfpu=fpv4-sp-d16
    CFLAGS   += $(FPU_FLAGS)
    LDFLAGS  += $(FPU_FLAGS)
endif

# --- Build Rules ---
FIRMWARE_BIN := firmware.bin

all: $(FIRMWARE_BIN)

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
	@echo "--- ALLEXOS DEBUG INFO ---"
	@echo "PROJECT_NAME: $(PROJECT_NAME)"
	@echo "TARGET_BOARD: $(TARGET_BOARD)"
	@echo "BOARD_DIR:    $(BOARD_DIR)"
	@echo "USE_FPU:      $(USE_FPU)"
	@echo "STACK_SIZE:   $(STACK_SIZE)"
	@echo "CFLAGS:       $(CFLAGS)"