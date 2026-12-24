#include <trees/rb_tree.h>

#include <iso646.h>
#include <assert.h>
#include <limits.h>
#include <stdio.h>

#include "tree_sequences.h"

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
check_rb_sequence(const tree_step *steps)
{
    rb_tree tree = rb_tree_create();
    for (int i = 0; i < SEQUENCE_LENGTH; ++i) {
        const tree_step *step = &steps[i];
        if (step->insert) {
            __rb_tree_node *node = rb_tree_insert(&tree, step->key, step->value);
            assert(node and node->node_base.key == step->key and node->node_base.value == step->value);
        }
        else {
            rb_tree_erase(&tree, step->key);
        }

        assert_rb_tree_properties(&tree, step->size);
        __tree_node_base *root = (__tree_node_base *)tree.__root;
        for (int j = 0; j < SEQUENCE_KEY_COUNT; ++j) {
            const __tree_node_base *node = __tree_find_or_parent(root, sequence_keys[j]);
            assert((node and node->key == sequence_keys[j]) == step->present[j]);
            if (step->present[j]) {
                assert(node->value == sequence_values[j]);
            }
        }
    }
    rb_tree_destroy(&tree);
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
shuffle_keys(int *keys, int count)
{
    for (int i = count - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);
        int tmp = keys[i];
        keys[i] = keys[j];
        keys[j] = tmp;
    }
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
    shuffle_keys(keys, COUNT);
    test_insert_sequence(keys, COUNT);
}

static void
test_rb_tree_insert_erase_stress(void)
{
    enum { COUNT = 10000 };
    rb_tree tree = rb_tree_create();
    int keys[COUNT];
    for (int i = 0; i < COUNT; ++i) {
        keys[i] = i;
    }

    srand(42);
    shuffle_keys(keys, COUNT);
    for (int i = 0; i < COUNT; ++i) {
        rb_tree_insert(&tree, keys[i], keys[i]);
        assert_rb_tree_properties(&tree, i + 1);
    }

    shuffle_keys(keys, COUNT);
    for (int i = 0; i < COUNT; ++i) {
        rb_tree_erase(&tree, keys[i]);
        assert_rb_tree_properties(&tree, COUNT - i - 1);
    }
    rb_tree_destroy(&tree);
}

static void
assert_expected_values(const __tree_node_base *node, const int *values, int key_count)
{
    if (node == NULL) {
        return;
    }
    assert(node->key >= 0 and node->key < key_count);
    assert(values[node->key] != 0 and node->value == values[node->key]);
    assert_expected_values(node->left, values, key_count);
    assert_expected_values(node->right, values, key_count);
}

static void
test_rb_tree_erase_roots(void)
{
    enum { COUNT = 127 };
    int values[COUNT] = {0};
    rb_tree tree = rb_tree_create();

    // Дважды заполняем то же дерево одними ключами с разными значениями.
    for (int sign = 1; sign >= -1; sign -= 2) {
        for (int i = 0; i < COUNT; ++i) {
            int key = sign > 0 ? i : COUNT - 1 - i;
            values[key] = sign * (key + 1);
            rb_tree_insert(&tree, key, values[key]);
        }
        assert_rb_tree_properties(&tree, COUNT);

        for (int remaining = COUNT - 1; remaining >= 0; --remaining) {
            int key = tree.__root->node_base.key;
            assert(key >= 0 and key < COUNT);
            assert(tree.__root->node_base.value == values[key]);
            values[key] = 0;
            rb_tree_erase(&tree, key);
            assert_rb_tree_properties(&tree, remaining);
            assert_expected_values((const __tree_node_base *)tree.__root, values, COUNT);

            // Повторное удаление не должно затронуть преемника, даже у корня.
            rb_tree_erase(&tree, key);
            assert_rb_tree_properties(&tree, remaining);
            assert_expected_values((const __tree_node_base *)tree.__root, values, COUNT);
        }
    }
    rb_tree_destroy(&tree);
}

static void
test_rb_tree_mixed_operations(void)
{
    enum { KEY_COUNT = 1024, OPERATIONS = 20000 };
    // Ноль означает отсутствие ключа. Значение — номер первой вставки после удаления.
    int values[KEY_COUNT] = {0};
    size_t size = 0;
    rb_tree tree = rb_tree_create();

    srand(12345);
    for (int step = 1; step <= OPERATIONS; ++step) {
        int key = rand() % KEY_COUNT;
        if (rand() < RAND_MAX / 2) {
            rb_tree_insert(&tree, key, step);
            if (values[key] == 0) {
                values[key] = step;
                ++size;
            }
        }
        else {
            rb_tree_erase(&tree, key);
            if (values[key] != 0) {
                values[key] = 0;
                --size;
            }
        }

        assert_rb_tree_properties(&tree, size);
        assert_expected_values((const __tree_node_base *)tree.__root, values, KEY_COUNT);
    }
    rb_tree_destroy(&tree);
}

static void
test_rb_tree_erase_red_leaf(int key)
{
    rb_tree tree = rb_tree_create();
    rb_tree_insert(&tree, 10, 100);
    __rb_tree_node *leaf = rb_tree_insert(&tree, key, 200);
    assert_rb_tree_properties(&tree, 2);
    assert(leaf->color == RB_TREE_NODE_COLOR_RED);
    assert(leaf->node_base.left == NULL and leaf->node_base.right == NULL);

    rb_tree_erase(&tree, key);

    assert_rb_tree_properties(&tree, 1);
    assert(tree.__root->node_base.key == 10);
    assert(tree.__root->node_base.value == 100);
    rb_tree_destroy(&tree);
}

static void
test_rb_tree_erase_black_with_red_child(int key, int child_key)
{
    rb_tree tree = rb_tree_create();
    const int root_key = 20;
    const int sibling_key = key < root_key ? 30 : 10;
    const size_t size = key == root_key ? 2 : 4;
    if (key not_eq root_key) {
        rb_tree_insert(&tree, root_key, 200);
        rb_tree_insert(&tree, sibling_key, sibling_key * 10);
    }
    __rb_tree_node *target = rb_tree_insert(&tree, key, key * 10);
    __rb_tree_node *child = rb_tree_insert(&tree, child_key, child_key * 10);

    assert_rb_tree_properties(&tree, size);
    assert((target == tree.__root) == (key == root_key));
    assert(target->color == RB_TREE_NODE_COLOR_BLACK);
    assert(target->node_base.left == (child_key < key ? &child->node_base : NULL));
    assert(target->node_base.right == (child_key > key ? &child->node_base : NULL));
    assert(child->color == RB_TREE_NODE_COLOR_RED);

    rb_tree_erase(&tree, key);

    assert_rb_tree_properties(&tree, size - 1);
    const __tree_node_base *root = &tree.__root->node_base;
    const __tree_node_base *replacement = root;
    if (key not_eq root_key) {
        assert(root->key == root_key and root->value == 200);
        const __tree_node_base *sibling = key < root_key ? root->right : root->left;
        assert(sibling and sibling->key == sibling_key and sibling->value == sibling_key * 10);
        replacement = key < root_key ? root->left : root->right;
    }
    assert(replacement and replacement->key == child_key);
    assert(replacement->value == child_key * 10);
    assert(((const __rb_tree_node *)replacement)->color == RB_TREE_NODE_COLOR_BLACK);
    rb_tree_destroy(&tree);
}

static void
test_rb_tree_erase_only_node(void)
{
    rb_tree tree = rb_tree_create();
    rb_tree_insert(&tree, 1, 10);
    assert_rb_tree_properties(&tree, 1);
    rb_tree_erase(&tree, 1);
    assert_rb_tree_properties(&tree, 0);
    rb_tree_destroy(&tree);
}

enum sibling_case {
    RED_SIBLING,
    BLACK_CHILDREN,
    RED_INNER,
    RED_OUTER,
    BOTH_RED
};

static int
is_red(const __tree_node_base *node)
{
    return node and ((const __rb_tree_node *)node)->color == RB_TREE_NODE_COLOR_RED;
}

static void
test_rb_tree_erase_black_leaf(enum sibling_case scenario, int sign)
{
    // Смена знака ключей зеркально отражает дерево.
    int keys[] = {2, 1, 4, 3, 5, 6};
    size_t count = 4;
    if (scenario == RED_OUTER) {
        keys[3] = 5;
    }
    else if (scenario == BOTH_RED) {
        count = 5;
    }
    else if (scenario == RED_SIBLING) {
        count = 6;
    }

    rb_tree tree = rb_tree_create();
    for (size_t i = 0; i < count; ++i) {
        rb_tree_insert(&tree, sign * keys[i], keys[i] * 10);
    }
    if (scenario == BLACK_CHILDREN) {
        // Убираем красный лист, чтобы у брата остались два NIL.
        rb_tree_erase(&tree, sign * keys[--count]);
    }
    assert_rb_tree_properties(&tree, count);
    const __tree_node_base *root = &tree.__root->node_base;
    const __tree_node_base *leaf = sign > 0 ? root->left : root->right;
    const __tree_node_base *sibling = sign > 0 ? root->right : root->left;
    assert(leaf and leaf->key == sign and not is_red(leaf));
    assert(leaf->left == NULL and leaf->right == NULL);
    assert(sibling and is_red(sibling) == (scenario == RED_SIBLING));
    const __tree_node_base *inner = sign > 0 ? sibling->left : sibling->right;
    const __tree_node_base *outer = sign > 0 ? sibling->right : sibling->left;
    assert(is_red(inner) == (scenario == RED_INNER or scenario == BOTH_RED));
    assert(is_red(outer) == (scenario == RED_OUTER or scenario == BOTH_RED));

    rb_tree_erase(&tree, sign);

    assert_rb_tree_properties(&tree, count - 1);
    for (size_t i = 0; i < count; ++i) {
        if (keys[i] == 1) {
            continue;
        }
        int key = sign * keys[i];
        const __tree_node_base *node = __tree_find_or_parent(&tree.__root->node_base, key);
        assert(node and node->key == key and node->value == keys[i] * 10);
    }
    rb_tree_destroy(&tree);
}

static void
test_erase_black_leaf_parent_color(int sign, __rb_tree_node_color parent_color)
{
    // Для sign = 1 перед удалением 1 дерево имеет вид
    //           4B
    //          /  ╲
    //       2R/B   6B
    //       /  ╲   / ╲
    //      1B  3B 5B 7B
    // При красном родителе 2 узлы 5 и 7 отсутствуют.
    const int keys[] = {4, 2, 6, 1, 3, 5, 7};
    const size_t count = parent_color == RB_TREE_NODE_COLOR_RED ? 5 : COUNT_OF(keys);
    __rb_tree_node *nodes[COUNT_OF(keys)];
    rb_tree tree = rb_tree_create();
    for (size_t i = 0; i < count; ++i) {
        nodes[i] = rb_tree_insert(&tree, sign * keys[i], keys[i] * 10);
    }
    if (parent_color == RB_TREE_NODE_COLOR_RED) {
        // Вставка 0 вызывает перекраску. Убираем временный красный лист.
        rb_tree_insert(&tree, 0, 0);
        rb_tree_erase(&tree, 0);
    }
    else {
        // Для подъёма к корню задаём чёрный цвет всем четырём листьям.
        for (size_t i = 3; i < count; ++i) {
            nodes[i]->color = RB_TREE_NODE_COLOR_BLACK;
        }
    }
    assert_rb_tree_properties(&tree, count);

    const __tree_node_base *root = &tree.__root->node_base;
    const __tree_node_base *parent = sign > 0 ? root->left : root->right;
    const __tree_node_base *uncle = sign > 0 ? root->right : root->left;
    assert(root->key == sign * 4);
    assert(parent and parent->key == sign * 2);
    assert(is_red(parent) == (parent_color == RB_TREE_NODE_COLOR_RED));
    assert(uncle and uncle->key == sign * 6 and not is_red(uncle));
    assert(not is_red(uncle->left) and not is_red(uncle->right));
    const __tree_node_base *leaf = sign > 0 ? parent->left : parent->right;
    const __tree_node_base *sibling = sign > 0 ? parent->right : parent->left;
    assert(leaf and leaf->key == sign and not is_red(leaf));
    assert(not leaf->left and not leaf->right);
    assert(sibling and sibling->key == sign * 3 and not is_red(sibling));
    assert(not sibling->left and not sibling->right);

    rb_tree_erase(&tree, sign);

    assert_rb_tree_properties(&tree, count - 1);
    for (size_t i = 0; i < count; ++i) {
        if (keys[i] == 1) {
            continue;
        }
        int key = sign * keys[i];
        const __tree_node_base *node = __tree_find_or_parent(&tree.__root->node_base, key);
        assert(node and node->key == key and node->value == keys[i] * 10);
        // Брат 3 краснеет всегда. Если 2 был чёрным, балансировка
        // поднимается ещё на уровень и перекрашивает также 6.
        int red = keys[i] == 3 or (keys[i] == 6 and parent_color == RB_TREE_NODE_COLOR_BLACK);
        assert(is_red(node) == red);
    }
    rb_tree_destroy(&tree);
}

// Поддеревья между указанными вершинами полностью чёрные.
// После поворота вокруг 16 новым братом станет 32 или 24.
static __tree_node_base *
build_cascade_subtree(int first, int last, int sign, enum sibling_case scenario,
                      __tree_node_base *parent)
{
    if (first > last) {
        return NULL;
    }

    int key = (first + last) / 2;
    if (first == 1 and last == 55) {
        key = 16;
    }
    else if (first == 17 and last == 55) {
        key = 40;
    }
    else if (first == 17 and last == 39) {
        key = scenario == RED_INNER ? 32 : 24;
    }

    __rb_tree_node *node = malloc(sizeof(*node));
    assert(node);
    int red_child = scenario == RED_INNER ? 24 : 32;
    node->color = (key == 40 or key == red_child)
        ? RB_TREE_NODE_COLOR_RED : RB_TREE_NODE_COLOR_BLACK;
    __tree_node_base *base = &node->node_base;
    base->key = sign * key;
    base->value = key * 10;
    base->parent = parent;
    __tree_node_base *lower = build_cascade_subtree(first, key - 1, sign, scenario, base);
    __tree_node_base *higher = build_cascade_subtree(key + 1, last, sign, scenario, base);
    base->left = sign > 0 ? lower : higher;
    base->right = sign > 0 ? higher : lower;
    return base;
}

static void
test_erase_black_leaf_cascade(int sign, enum sibling_case scenario)
{
    // Удаление 1 поднимает дефицит чёрной высоты через 2, 4 и 8.
    // У корня 16 встречается красный брат 40, затем чёрный брат
    // с красным внутренним (24) или внешним (32) ребёнком.
    rb_tree tree = rb_tree_create();
    tree.__root = (__rb_tree_node *)build_cascade_subtree(1, 55, sign, scenario, NULL);
    tree.__size = 55;
    assert_rb_tree_properties(&tree, 55);

    rb_tree_erase(&tree, sign);

    assert_rb_tree_properties(&tree, 54);
    assert(tree.__root->node_base.key == sign * 40);
    for (int key = 2; key <= 55; ++key) {
        const __tree_node_base *node = __tree_find_or_parent(&tree.__root->node_base, sign * key);
        assert(node and node->key == sign * key and node->value == key * 10);
        // Три перекраски при подъёме и красная вершина после поворотов.
        int red = key == 3 or key == 6 or key == 12 or key == 24;
        assert(is_red(node) == red);
    }
    rb_tree_destroy(&tree);
}


static void
check_erase_two_children(const int *keys, size_t count, int key, int successor_key)
{
    rb_tree tree = rb_tree_create();
    for (size_t i = 0; i < count; ++i) {
        rb_tree_insert(&tree, keys[i], keys[i] * 10);
    }
    assert_rb_tree_properties(&tree, count);
    __tree_node_base *root = &tree.__root->node_base;
    const __tree_node_base *target = __tree_find_or_parent(root, key);
    assert(target and target->key == key and target->left and target->right);
    assert((target == root) == (key == keys[0]));
    const __tree_node_base *successor = target->right;
    while (successor->left) {
        successor = successor->left;
    }
    assert(successor->key == successor_key);

    rb_tree_erase(&tree, key);

    assert_rb_tree_properties(&tree, count - 1);
    root = &tree.__root->node_base;
    for (size_t i = 0; i < count; ++i) {
        const __tree_node_base *node = __tree_find_or_parent(root, keys[i]);
        if (keys[i] == key) {
            assert(node == NULL or node->key not_eq key);
        }
        else {
            assert(node and node->key == keys[i] and node->value == keys[i] * 10);
        }
    }
    rb_tree_destroy(&tree);
}

static void
test_rb_tree_erase_two_children(void)
{
    // Каждый вызов строит новое дерево из первых count ключей.
    const int keys[] = {40, 20, 60, 10, 30, 50, 70, 5, 15, 25, 35, 45, 55, 65, 75};
    // Корень. Преемник — правый ребёнок либо минимум глубже в поддереве.
    check_erase_two_children(keys, 3, 40, 60);
    check_erase_two_children(keys, 4, 40, 60);
    check_erase_two_children(keys, 7, 40, 50);
    check_erase_two_children(keys, COUNT_OF(keys), 40, 45);

    // Внутренние узлы слева и справа от корня.
    check_erase_two_children(keys, 7, 20, 30);
    check_erase_two_children(keys, 7, 60, 70);
    check_erase_two_children(keys, COUNT_OF(keys), 20, 25);
    check_erase_two_children(keys, COUNT_OF(keys), 60, 65);

    // У чёрного преемника есть красный правый ребёнок.
    const int direct[] = {40, 20, 60, 70};
    const int deeper[] = {40, 20, 60, 10, 30, 50, 70, 55};
    check_erase_two_children(direct, COUNT_OF(direct), 40, 60);
    check_erase_two_children(deeper, COUNT_OF(deeper), 40, 50);
    const int internal[] = {40, 20, 60, 10, 30, 50, 70, 75};
    check_erase_two_children(internal, COUNT_OF(internal), 60, 70);
}

static void
test_erase_red_sibling_with_red_grandchild(void)
{
    //          20B
    //        /     ╲
    //      10B     50R
    //             /   ╲
    //           40B   60B
    //          /
    //        30R
    rb_tree tree = rb_tree_create();
    rb_tree_insert(&tree, 20, 200);
    rb_tree_insert(&tree, 10, 100);
    rb_tree_insert(&tree, 50, 500);
    rb_tree_insert(&tree, 40, 400);
    rb_tree_insert(&tree, 60, 600);
    rb_tree_insert(&tree, 30, 300);
    assert_rb_tree_properties(&tree, 6);

    rb_tree_erase(&tree, 10);

    assert_rb_tree_properties(&tree, 5);
    rb_tree_destroy(&tree);
}

int
main(void)
{
    test_rb_tree_insert_rotations();
    test_rb_tree_insert_recoloring();
    test_rb_tree_insert_duplicate();
    test_rb_tree_insert_all_permutations();
    test_rb_tree_insert_stress();

    test_rb_tree_erase_red_leaf(5);
    test_rb_tree_erase_red_leaf(15);

    test_rb_tree_erase_black_with_red_child(20, 15);
    test_rb_tree_erase_black_with_red_child(20, 25);
    test_rb_tree_erase_black_with_red_child(10, 5);
    test_rb_tree_erase_black_with_red_child(10, 15);
    test_rb_tree_erase_black_with_red_child(30, 25);
    test_rb_tree_erase_black_with_red_child(30, 35);

    test_rb_tree_erase_only_node();
    for (int sign = 1; sign >= -1; sign -= 2)
    {
        test_erase_black_leaf_parent_color(sign, RB_TREE_NODE_COLOR_RED);
        test_erase_black_leaf_parent_color(sign, RB_TREE_NODE_COLOR_BLACK);
        test_erase_black_leaf_cascade(sign, RED_INNER);
        test_erase_black_leaf_cascade(sign, RED_OUTER);
        test_rb_tree_erase_black_leaf(RED_SIBLING, sign);
        test_rb_tree_erase_black_leaf(BLACK_CHILDREN, sign);
        test_rb_tree_erase_black_leaf(RED_INNER, sign);
        test_rb_tree_erase_black_leaf(RED_OUTER, sign);
        test_rb_tree_erase_black_leaf(BOTH_RED, sign);
    }

    test_rb_tree_erase_two_children();
    test_erase_red_sibling_with_red_grandchild();
    test_tree_sequences(check_rb_sequence);
    test_rb_tree_erase_roots();
    test_rb_tree_insert_erase_stress();
    test_rb_tree_mixed_operations();
    puts("All red-black tree tests passed!");
    return EXIT_SUCCESS;
}
