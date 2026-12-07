CC ?= gcc

BUILD_DIR := build
TARGET := $(BUILD_DIR)/termmicro_host

TERM_MICRO_INC_DIR := ../../inc
TERM_MICRO_SRC_DIR := ../../src

C_SOURCES := main.c \
             $(TERM_MICRO_SRC_DIR)/termmicro.c \
             $(TERM_MICRO_SRC_DIR)/termmicro_parser.c \
             $(TERM_MICRO_SRC_DIR)/termmicro_ringbuffer.c

OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(notdir $(C_SOURCES)))
VPATH := .:$(TERM_MICRO_SRC_DIR)

CFLAGS := -std=c99 -Wall -Wextra -Wpedantic -O2 -I$(TERM_MICRO_INC_DIR)

.PHONY: all clean run

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
