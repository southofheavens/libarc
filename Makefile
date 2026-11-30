CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -O0 -Iinclude

BUILD_DIR = build

SORTING_SRC = src/sorting/counting_sort.c
SORTING_TESTS = tests/sorting/counting_sort_tests.c

TREES_SRC = src/trees/avl_tree.c
TREES_TESTS = tests/trees/avl_tree_tests.c

TARGETS = $(BUILD_DIR)/counting_sort_tests \
          $(BUILD_DIR)/avl_tree_tests

.PHONY: all tests clean

all: tests

tests: $(TARGETS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/counting_sort_tests: $(SORTING_SRC) $(SORTING_TESTS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/avl_tree_tests: $(TREES_SRC) $(TREES_TESTS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -rf $(BUILD_DIR)
