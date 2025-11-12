CROSS_COMPILE ?= m68k-unknown-linux-gnu-

ifeq ($(origin CC), default)
CC := $(CROSS_COMPILE)gcc
endif

ifeq ($(origin AR), default)
AR := $(CROSS_COMPILE)ar
endif

QEMU ?= qemu-m68k-static
CLANG_FORMAT ?= clang-format

BUILD_DIR ?= build
INCLUDE_DIR := include
LIB_OUTPUT := $(BUILD_DIR)/lib/libmlibc.a

LIB_SRCS := $(shell find src -name '*.c')
FMT_FILES := $(shell find src -type f \( -name '*.c' -o -name '*.h' \))
LIB_OBJS := $(patsubst src/%.c,$(BUILD_DIR)/lib/%.o,$(LIB_SRCS))
CRT0_OBJ := $(BUILD_DIR)/lib/crt0.o

CFLAGS ?= -O2 -g
LIB_CFLAGS := $(CFLAGS) -ffreestanding -fno-builtin -nostdlib -I$(INCLUDE_DIR)

TEST_SRCS := $(shell find tests -name '*.c')
TESTS := $(patsubst tests/%.c,$(BUILD_DIR)/tests/%,$(TEST_SRCS))

.PHONY: all clean test run-tests fmt fmt-check

all: $(LIB_OUTPUT) $(CRT0_OBJ)

$(LIB_OUTPUT): $(LIB_OBJS)
	@mkdir -p $(dir $@)
	$(AR) rcs $@ $^

$(BUILD_DIR)/lib/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(LIB_CFLAGS) -c $< -o $@

$(CRT0_OBJ): src/crt/crt0.S
	@mkdir -p $(dir $@)
	$(CC) $(LIB_CFLAGS) -c $< -o $@

$(BUILD_DIR)/tests/%: tests/%.c $(LIB_OUTPUT) $(CRT0_OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -ffreestanding -fno-builtin -nostdlib -static -I$(INCLUDE_DIR) $(CRT0_OBJ) $< $(LIB_OUTPUT) -o $@

test: $(TESTS)
	@set -e; \
	for t in $(TESTS); do \
		echo "Running $$t ..."; \
		if ! $(QEMU) $$t; then \
            echo "Test $$t failed"; \
            exit 1; \
        fi; \
	done

run-tests: test

fmt:
	$(CLANG_FORMAT) -i $(FMT_FILES)

fmt-check:
	$(CLANG_FORMAT) --dry-run --Werror $(FMT_FILES)

clean:
	rm -rf $(BUILD_DIR)
