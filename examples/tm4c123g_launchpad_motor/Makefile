#
# AllexOS App Makefile
#

ALLEXOS_ROOT =	../..
PROJECT_NAME = examples/tm4c123g_launchpad_motor

# --- User Configuration ---
# Set these paths to match your installation, or define them in your environment.
# For the TivaC launchpad is it MANDATORY to have the TivaWare SDK in your machine
TIVAWARE_DIR = /Users/allexandresantos/Projects/tivaC/TivaWare
STATIC_LIB_DIR = $(TIVAWARE_DIR)/driverlib/gcc
PROGRAMMER_CLI	:= 

# --- Board Configuration ---
TARGET_BOARD	:= tm4c123g_launchpad
FLASH_ADDRESS	:= 0x00000000

# --- Configuration (Read from user config files) ---
HASH		:= \#
CONFIG_FILE	:= allexos_config/allexos_config.h

STACK_SIZE        := $(shell grep '^$(HASH)define OS_MSP_STACK_SIZE' $(CONFIG_FILE) | awk '{print $$3}')
USE_FPU           := $(shell grep '^$(HASH)define OS_USE_FPU' $(CONFIG_FILE) | awk '{print $$3}')

# --- Source Files & Paths ---
APP_SRC_DIRS		= drivers tasks drivers/ti
APP_SRCS			= main.c $(foreach dir, $(APP_SRC_DIRS), $(wildcard $(dir)/*.c))
APP_INCLUDE_DIRS 	= allexos_config $(APP_SRC_DIRS) $(TIVAWARE_DIR)
APP_CFLAGS 			= -DTARGET_IS_TM4C123_RB1 -DPART_TM4C123GH6PM
APP_LDFLAGS 		= -L$(STATIC_LIB_DIR) -ldriver

APP_INCLUDES = $(foreach dir,$(APP_INCLUDE_DIRS),-I$(dir))
APP_CFLAGS  += $(APP_INCLUDES)

include $(ALLEXOS_ROOT)/allexos_rules.mk

