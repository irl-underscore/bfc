BFC := bfc

BUILD ?= debug
ARGS ?=

SRC_DIR := src
BUILD_DIR := build
DST_DIR := $(BUILD_DIR)/$(BUILD)
OBJ_DIR := $(DST_DIR)/obj
BIN_DIR := bin
BIN_DST_DIR := $(BIN_DIR)/$(BUILD)

CC := gcc
CFLAGS = -Wall -Wextra
CFLAGS += --std=gnu99 -MMD -MP

LD := gcc
LFLAGS = -Wall -Wextra -lm

ifeq ($(BUILD),debug)
	CFLAGS += -D DEBUG=1 -g
else
	CFLAGS += -O3
endif

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

DEPS := $(OBJS:.o=.d)

.PHONY: all debug release
all: $(BIN_DST_DIR)/$(BFC)

dbg:
	$$(MAKE) BUILD=debug

rel:
	$(MAKE) BUILD=release

run: $(BIN_DST_DIR)/$(BFC)
	./$(BIN_DST_DIR)/$(BFC) $(ARGS)

$(BIN_DST_DIR)/$(BFC): $(OBJS) | $(BIN_DST_DIR)
	$(LD) $^ -o $@ $(LFLAGS)
ifeq ($(BUILD),release)
	strip $@
endif

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) -c $< -o $@ $(CFLAGS)

-include $(DEPS)
include install.mk

$(BIN_DST_DIR) $(OBJ_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(BIN_DIR)

clean-all: clean clean-test
