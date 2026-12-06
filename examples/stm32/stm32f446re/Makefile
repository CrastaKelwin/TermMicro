# Toolchain
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

# MCU configuration
CPU = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

# Directories
BUILD_DIR = build
TERM_MICRO_INC_DIR = ../../../inc
TERM_MICRO_SRC_DIR = ../../../src

CMSIS_CORE   = ../../../external/CMSIS_6/CMSIS/Core/Include
CMSIS_DEVICE = ../../../external/cmsis-device-f4/Include

# Include paths
INCLUDES = -I. \
           -I$(TERM_MICRO_INC_DIR) \
           -I$(CMSIS_CORE) \
           -I$(CMSIS_DEVICE)

# Compiler flags
CFLAGS = $(CPU) \
         -DSTM32F446xx \
         -O0 -g3 \
         -std=c99 \
         -Wall -Wextra \
         -ffunction-sections \
         -fdata-sections \
         $(INCLUDES)

# Linker flags
LDFLAGS = $(CPU) \
          -T STM32F446RETX_FLASH.ld \
          -Wl,--gc-sections \
          -Wl,-Map=$(BUILD_DIR)/firmware.map \
          --specs=nosys.specs

# Source files
C_SOURCES = main.c

C_SOURCES += $(wildcard $(TERM_MICRO_SRC_DIR)/*.c)

C_SOURCES += ../../../external/cmsis-device-f4/Source/Templates/system_stm32f4xx.c
ASM_SOURCES = ../../../external/cmsis-device-f4/Source/Templates/gcc/startup_stm32f446xx.s 

VPATH = .:$(TERM_MICRO_SRC_DIR):../../../external/cmsis-device-f4/Source/Templates:../../../external/cmsis-device-f4/Source/Templates/gcc

OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))

# Default target
all: $(BUILD_DIR)/firmware.elf \
     $(BUILD_DIR)/firmware.hex \
     $(BUILD_DIR)/firmware.bin

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile C files
$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble startup file
$(BUILD_DIR)/%.o: %.s | $(BUILD_DIR)
	$(CC) $(CPU) -x assembler-with-cpp -c $< -o $@

# Link
$(BUILD_DIR)/firmware.elf: $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SIZE) $@

# Generate HEX
$(BUILD_DIR)/firmware.hex: $(BUILD_DIR)/firmware.elf
	$(OBJCOPY) -O ihex $< $@

# Generate BIN
$(BUILD_DIR)/firmware.bin: $(BUILD_DIR)/firmware.elf
	$(OBJCOPY) -O binary $< $@

# Clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
