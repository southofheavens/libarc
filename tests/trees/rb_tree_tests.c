#include <trees/rb_tree.h>

#include <iso646.h>
#include <assert.h>
#include <limits.h>
#include <stdio.h>

#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))

static size_t
assert_subtree
(
    const __tree_node_base *node,
    const __tree_node_base *parent,
    const __tree_node_base *lower,
    const __tree_node_base *upper,
    size_t *count
)
{
    // Каждый отсутствующий ребёнок считается чёрным листом.
    if (node == NULL) {
        return 1;
    }

    assert(node->parent == parent);
    assert(lower == NULL or lower->key < node->key);
    assert(upper == NULL or node->key < upper->key);

    const __rb_tree_node *current = (const __rb_tree_node *)node;
    assert(current->color == RB_TREE_NODE_COLOR_RED or
           current->color == RB_TREE_NODE_COLOR_BLACK);
    if (current->color == RB_TREE_NODE_COLOR_RED and parent not_eq NULL) {
        assert(((const __rb_tree_node *)parent)->color == RB_TREE_NODE_COLOR_BLACK);
    }

    ++*count;
    size_t left = assert_subtree(node->left, node, lower, node, count);
    size_t right = assert_subtree(node->right, node, node, upper, count);
    assert(left == right);
    return left + (current->color == RB_TREE_NODE_COLOR_BLACK);
}

static void
assert_rb_tree_properties(const rb_tree *tree, size_t expected_size)
{
    assert((tree->__root == NULL) == (expected_size == 0));
    if (tree->__root not_eq NULL) {
        assert(tree->__root->color == RB_TREE_NODE_COLOR_BLACK);
    }

    size_t count = 0;
    assert_subtree((const __tree_node_base *)tree->__root, NULL, NULL, NULL, &count);
    assert(count == expected_size);
    assert(tree->__size == count);
}

static void
test_insert_sequence(const int *keys, size_t count)
{
    rb_tree tree = rb_tree_create();
    assert_rb_tree_properties(&tree, 0);

    for (size_t i = 0; i < count; ++i)
    {
        int value = (int)i + 100;
        __rb_tree_node *inserted = rb_tree_insert(&tree, keys[i], value);
        assert_rb_tree_properties(&tree, i + 1);

        __tree_node_base *node = __tree_find_or_parent(&tree.__root->node_base, keys[i]);
        assert(node not_eq NULL and node->key == keys[i]);
        assert(node->value == value);
        assert((__rb_tree_node *)node == inserted);
    }

    rb_tree_destroy(&tree);
}

enum { PERMUTATION_SIZE = 8 };

static void
check_insert_permutation(const int *keys)
{
    rb_tree tree = rb_tree_create();
    __rb_tree_node *addresses[PERMUTATION_SIZE];

    for (size_t i = 0; i < PERMUTATION_SIZE; ++i)
    {
        addresses[i] = rb_tree_insert(&tree, keys[i], 100 + (int)i);
        assert_rb_tree_properties(&tree, i + 1);

        for (size_t j = 0; j <= i; ++j)
        {
            __tree_node_base *node = __tree_find_or_parent(&tree.__root->node_base, keys[j]);
            assert(node not_eq NULL and node->key == keys[j]);
            assert(node->value == 100 + (int)j);
            assert((__rb_tree_node *)node == addresses[j]);
        }
    }

    rb_tree_destroy(&tree);
}

static size_t
check_insert_permutations(int *keys, size_t position)
{
    if (position == PERMUTATION_SIZE) {
        check_insert_permutation(keys);
        return 1;
    }

    size_t count = 0;
    for (size_t i = position; i < PERMUTATION_SIZE; ++i)
    {
        int saved = keys[position];
        keys[position] = keys[i];
        keys[i] = saved;

        count += check_insert_permutations(keys, position + 1);

        keys[i] = keys[position];
        keys[position] = saved;
    }
    return count;
}

static void
test_rb_tree_insert_all_permutations(void)
{
    int keys[PERMUTATION_SIZE] = {0, 1, 2, 3, 4, 5, 6, 7};
    size_t count = check_insert_permutations(keys, 0);
    assert(count == 40320);
}

static void
test_rb_tree_insert_rotations(void)
{
    const int orders[][3] = {
        {30, 20, 10}, // LL
        {30, 10, 20}, // LR
        {10, 20, 30}, // RR
        {10, 30, 20}  // RL
    };
    for (size_t i = 0; i < COUNT_OF(orders); ++i) {
        test_insert_sequence(orders[i], COUNT_OF(orders[i]));
    }
}

static void
test_rb_tree_insert_recoloring(void)
{
    const int keys[] = {41, 38, 31, 12, 19, 8, 7, 6, 5, 4, 3, 2, 1};
    int mirrored[COUNT_OF(keys)];
    for (size_t i = 0; i < COUNT_OF(keys); ++i) {
        mirrored[i] = -keys[i];
    }
    test_insert_sequence(keys, COUNT_OF(keys));
    test_insert_sequence(mirrored, COUNT_OF(mirrored));
}

static void
test_rb_tree_insert_duplicate(void)
{
    rb_tree tree = rb_tree_create();
    const int keys[] = {0, INT_MIN, INT_MAX};
    for (size_t i = 0; i < COUNT_OF(keys); ++i)
    {
        rb_tree_insert(&tree, keys[i], 42);
        assert_rb_tree_properties(&tree, i + 1);
    }
    for (size_t i = 0; i < COUNT_OF(keys); ++i)
    {
        __rb_tree_node *existing = rb_tree_insert(&tree, keys[i], 99);
        assert_rb_tree_properties(&tree, COUNT_OF(keys));
        assert(existing not_eq NULL and existing->node_base.key == keys[i]);
        assert(existing->node_base.value == 42);
        assert(&existing->node_base == __tree_find_or_parent(&tree.__root->node_base, keys[i]));
    }
    rb_tree_destroy(&tree);
}

static void
test_rb_tree_insert_stress(void)
{
    enum { COUNT = 2000 };
    int keys[COUNT];
    for (int i = 0; i < COUNT; ++i) {
        keys[i] = i;
    }
    test_insert_sequence(keys, COUNT);

    for (int i = 0; i < COUNT; ++i) {
        keys[i] = COUNT - 1 - i;
    }
    test_insert_sequence(keys, COUNT);

    srand(42);
    for (int i = COUNT - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);
        int tmp = keys[i];
        keys[i] = keys[j];
        keys[j] = tmp;
    }
    test_insert_sequence(keys, COUNT);
}

int
main(void)
{
    test_rb_tree_insert_rotations();
    test_rb_tree_insert_recoloring();
    test_rb_tree_insert_duplicate();
    test_rb_tree_insert_all_permutations();
    test_rb_tree_insert_stress();

    puts("All red-black tree insertion tests passed!");
    return EXIT_SUCCESS;
}
