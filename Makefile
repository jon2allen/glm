# glm — Novel Algorithm Variants in C
# Build: static library (libglm.a) + test harness
# Targets: all, run, clean

CC      ?= cc
CFLAGS  ?= -std=c11 -Wall -Wextra -O2 -Iinclude
AR      ?= ar
ARFLAGS  = rcs

BUILD    = build
SRC_DIR  = src
INC_DIR  = include
TEST_DIR = tests

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD)/%.o,$(SRCS))
LIB  = $(BUILD)/libglm.a
TEST_BIN = $(BUILD)/test_main

.PHONY: all run clean

all: $(LIB) $(TEST_BIN)

$(LIB): $(OBJS) | $(BUILD)
	$(AR) $(ARFLAGS) $@ $^

$(TEST_BIN): $(TEST_DIR)/test_main.c $(LIB) | $(BUILD)
	$(CC) $(CFLAGS) $< -L$(BUILD) -lglm -o $@

$(BUILD)/%.o: $(SRC_DIR)/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

run: all
	./$(TEST_BIN)

clean:
	rm -rf $(BUILD)
