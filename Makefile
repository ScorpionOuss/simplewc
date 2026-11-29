CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -g

SRC_DIR := src
TEST_DIR := tests
FUNCTIONAL_DIR := $(TEST_DIR)/functional
BUILD := build

EXE := simplewc
PROG := $(BUILD)/$(EXE)

TEST_STR := $(BUILD)/test_str
TEST_FILE := $(BUILD)/test_file

PYTHON ?= python3

SRCS := $(SRC_DIR)/main.c $(SRC_DIR)/simplewc.c
HDRS := $(SRC_DIR)/simplewc.h

TEST_COMMON_SRCS := $(TEST_DIR)/harness.c \
                    $(SRC_DIR)/simplewc.c

TEST_COMMON_HDRS := $(TEST_DIR)/harness.h \
                    $(SRC_DIR)/simplewc.h

TEST_STR_SRCS := $(TEST_DIR)/test_str.c \
                 $(TEST_COMMON_SRCS)

TEST_FILE_SRCS := $(TEST_DIR)/test_file.c \
                  $(TEST_COMMON_SRCS)

.PHONY: all test test-unit test-functional clean

all: $(PROG)

$(PROG): $(SRCS) $(HDRS) | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

$(TEST_STR): $(TEST_STR_SRCS) $(TEST_COMMON_HDRS) | $(BUILD)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -I$(TEST_DIR) -o $@ $(TEST_STR_SRCS)

$(TEST_FILE): $(TEST_FILE_SRCS) $(TEST_COMMON_HDRS) | $(BUILD)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -I$(TEST_DIR) -o $@ $(TEST_FILE_SRCS)

test-unit: $(TEST_STR) $(TEST_FILE)
	./$(TEST_STR)
	./$(TEST_FILE)

test-functional: $(PROG)
	SIMPLEWC=$(abspath $(PROG)) $(PYTHON) -m unittest discover \
		-s $(FUNCTIONAL_DIR) -p "test_*.py" -v

test: test-unit test-functional

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)
