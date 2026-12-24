CC = cc
CFLAGS = -std=c11 -Wall -Wextra -g -O0 -Iinclude

BUILD_DIR = build

# Counting sort
SORTING_SRC = src/sorting/counting_sort.c
SORTING_TESTS = tests/sorting/counting_sort_tests.c

# Common tree helpers
TREES_COMMON_SRC = src/trees/helpers.c
TREES_COMMON_TESTS = tests/trees/helpers_tests.c

# AVL tree
AVL_TREE_SRC = src/trees/avl_tree.c
AVL_TREE_TESTS = tests/trees/avl_tree_tests.c

# Red-black tree
RB_TREE_SRC = src/trees/rb_tree.c
RB_TREE_TESTS = tests/trees/rb_tree_tests.c

TARGETS = $(BUILD_DIR)/counting_sort_tests \
          $(BUILD_DIR)/helpers_tests \
          $(BUILD_DIR)/avl_tree_tests

ifneq ($(shell test -s $(RB_TREE_TESTS) && echo yes),)
TARGETS += $(BUILD_DIR)/rb_tree_tests
endif

.PHONY: all tests clean

all: tests

tests: $(TARGETS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/counting_sort_tests: $(SORTING_SRC) $(SORTING_TESTS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/helpers.o: $(TREES_COMMON_SRC) include/trees/helpers.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/helpers_tests: $(TREES_COMMON_TESTS) $(BUILD_DIR)/helpers.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/avl_tree_tests: $(AVL_TREE_SRC) $(BUILD_DIR)/helpers.o $(AVL_TREE_TESTS) tests/trees/tree_sequences.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(filter %.c %.o,$^) -o $@

$(BUILD_DIR)/rb_tree_tests: $(RB_TREE_SRC) $(BUILD_DIR)/helpers.o $(RB_TREE_TESTS) tests/trees/tree_sequences.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(filter %.c %.o,$^) -o $@

clean:
	rm -rf $(BUILD_DIR)
