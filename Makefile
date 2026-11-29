
CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -g

SRC_DIR := src
TEST_DIR := tests
BUILD := build

EXE := simplewc
PROG := $(BUILD)/$(EXE)
TEST_EXE := $(BUILD)/test_str

SRCS := $(SRC_DIR)/main.c $(SRC_DIR)/simplewc.c
HDRS := $(SRC_DIR)/simplewc.h

TEST_SRCS := $(TEST_DIR)/test_str.c \
             $(TEST_DIR)/harness.c \
             $(SRC_DIR)/simplewc.c

TEST_HDRS := $(TEST_DIR)/harness.h \
             $(SRC_DIR)/simplewc.h

.PHONY: all test clean

all: $(PROG)

$(PROG): $(SRCS) $(HDRS) | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

$(TEST_EXE): $(TEST_SRCS) $(TEST_HDRS) | $(BUILD)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -I$(TEST_DIR) -o $@ $(TEST_SRCS)

test: $(TEST_EXE)
	./$(TEST_EXE)

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)
