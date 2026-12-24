#ifndef __TESTS_TREE_SEQUENCES_H__
#define __TESTS_TREE_SEQUENCES_H__

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>

enum { SEQUENCE_KEY_COUNT = 5, SEQUENCE_LENGTH = 2 * SEQUENCE_KEY_COUNT };
static const int sequence_keys[SEQUENCE_KEY_COUNT] = {INT_MIN, -1, 0, 1, INT_MAX};
static const int sequence_values[SEQUENCE_KEY_COUNT] = {0, INT_MAX, -7, INT_MIN, 42};

typedef struct tree_step
{
    int key;
    int value;
    bool insert;
    bool present[SEQUENCE_KEY_COUNT];
    size_t size;
} tree_step;

// Первое появление индекса означает вставку, второе — удаление.
// Перебираем в том числе порядки, где удаления начинаются до конца вставок.
static size_t
enumerate_sequences(tree_step *steps, int *uses, int depth, void (*check)(const tree_step *))
{
    if (depth == SEQUENCE_LENGTH) {
        check(steps);
        return 1;
    }

    size_t count = 0;
    tree_step *step = &steps[depth];
    for (int i = 0; i < SEQUENCE_KEY_COUNT; ++i) {
        if (uses[i] == 2) {
            continue;
        }
        step->key = sequence_keys[i];
        step->value = sequence_values[i];
        step->insert = uses[i] == 0;
        ++uses[i];
        step->size = 0;
        for (int j = 0; j < SEQUENCE_KEY_COUNT; ++j) {
            step->present[j] = uses[j] == 1;
            step->size += step->present[j];
        }
        count += enumerate_sequences(steps, uses, depth + 1, check);
        --uses[i];
    }
    return count;
}

static void
test_tree_sequences(void (*check)(const tree_step *))
{
    tree_step steps[SEQUENCE_LENGTH];
    int uses[SEQUENCE_KEY_COUNT] = {0};
    size_t count = enumerate_sequences(steps, uses, 0, check);
    assert(count == 113400); // 10! / 2^5
}

#endif // __TESTS_TREE_SEQUENCES_H__
