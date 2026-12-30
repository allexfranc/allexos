#
# AllexOS App Makefile
#

ALLEXOS_ROOT =	../..
PROJECT_NAME = stm32f407_discovery_engine_sound

# --- User Configuration ---
# Set these paths to match your installation, or define them in your environment.
# Example for Windows/MSYS2:
LIBOPENCM3_DIR	:= /Users/allexandresantos/Projects/allexos/c-libs/libopencm3
PROGRAMMER_CLI	:= "/Applications/STMicroelectronics/STM32Cube/STM32CubeProgrammer/STM32CubeProgrammer.app/Contents/Resources/bin/STM32_Programmer_CLI"

# --- Board Configuration ---
TARGET_BOARD	:= stm32f407_discovery
FLASH_ADDRESS	:= 0x08000000

# --- Configuration (Read from user config files) ---
HASH		:= \#
CONFIG_FILE	:= allexos_config/allexos_config.h

STACK_SIZE        := $(shell grep '^$(HASH)define OS_MSP_STACK_SIZE' $(CONFIG_FILE) | awk '{print $$3}')
USE_FPU           := $(shell grep '^$(HASH)define OS_USE_FPU' $(CONFIG_FILE) | awk '{print $$3}')
USES_LIB_OPEN_CM3 := $(shell grep '^$(HASH)define OS_USES_LIB_OPEN_CM3' $(CONFIG_FILE) | awk '{print $$3}')

# --- Source Files & Paths ---
APP_SRC_DIRS		= drivers tasks 
APP_SRCS			= main.c $(foreach dir, $(APP_SRC_DIRS), $(wildcard $(dir)/*.c))
APP_INCLUDE_DIRS 	= allexos_config $(APP_SRC_DIRS)
APP_CFLAGS 			=
APP_LDFLAGS 		=

ifeq ($(USES_LIB_OPEN_CM3), 1)
	APP_INCLUDE_DIRS 	+= $(LIBOPENCM3_DIR)/include
	APP_LDFLAGS      	+= -L$(LIBOPENCM3_DIR)/lib -lopencm3_stm32f4
	APP_CFLAGS			+= -DSTM32F4
endif

APP_INCLUDES = $(foreach dir,$(APP_INCLUDE_DIRS),-I$(dir))
APP_CFLAGS  += $(APP_INCLUDES)

include $(ALLEXOS_ROOT)/allexos_rules.mk

