#include <trees/helpers.h>

#include <assert.h>
#include <stdio.h>

static void
test_find_or_parent_empty(void)
{
    assert(__tree_find_or_parent(NULL, 10) == NULL);
}

static void
test_find_or_parent_single_node(void)
{
    __tree_node_base node = {.key = 10};

    __tree_node_base *root = &node;

    assert(__tree_find_or_parent(root, 10) == &node);

    /* Missing keys. */
    assert(__tree_find_or_parent(root, 5) == &node);
    assert(__tree_find_or_parent(root, 15) == &node);

    assert(node.left == NULL);
    assert(node.right == NULL);
}

static void
test_find_or_parent_existing(void)
{
    __tree_node_base n10 = {.key = 10};
    __tree_node_base n5  = {.key = 5};
    __tree_node_base n20 = {.key = 20};
    __tree_node_base n15 = {.key = 15};
    __tree_node_base n30 = {.key = 30};

    n10.left = &n5;
    n10.right = &n20;

    n5.parent = &n10;

    n20.parent = &n10;
    n20.left = &n15;
    n20.right = &n30;

    n15.parent = &n20;
    n30.parent = &n20;

    __tree_node_base *root = &n10;

    assert(__tree_find_or_parent(root, 10) == &n10);
    assert(__tree_find_or_parent(root, 5) == &n5);
    assert(__tree_find_or_parent(root, 20) == &n20);
    assert(__tree_find_or_parent(root, 15) == &n15);
    assert(__tree_find_or_parent(root, 30) == &n30);
}

static void
test_find_or_parent_missing(void)
{
    __tree_node_base n10 = {.key = 10};
    __tree_node_base n5  = {.key = 5};
    __tree_node_base n20 = {.key = 20};
    __tree_node_base n15 = {.key = 15};
    __tree_node_base n30 = {.key = 30};

    n10.left = &n5;
    n10.right = &n20;

    n5.parent = &n10;

    n20.parent = &n10;
    n20.left = &n15;
    n20.right = &n30;

    n15.parent = &n20;
    n30.parent = &n20;

    __tree_node_base *root = &n10;

    /* Missing key smaller than minimum. */
    assert(__tree_find_or_parent(root, 3) == &n5);
    assert(n5.left == NULL);

    /* Missing key between 5 and 10. */
    assert(__tree_find_or_parent(root, 7) == &n5);
    assert(n5.right == NULL);

    /* Missing key between 10 and 15. */
    assert(__tree_find_or_parent(root, 12) == &n15);
    assert(n15.left == NULL);

    /* Missing key between 15 and 20. */
    assert(__tree_find_or_parent(root, 17) == &n15);
    assert(n15.right == NULL);

    /* Missing key greater than maximum. */
    assert(__tree_find_or_parent(root, 35) == &n30);
    assert(n30.right == NULL);
}

static void
test_find_or_parent_deep_missing(void)
{
    __tree_node_base n50 = {.key = 50};
    __tree_node_base n30 = {.key = 30};
    __tree_node_base n70 = {.key = 70};
    __tree_node_base n20 = {.key = 20};
    __tree_node_base n40 = {.key = 40};
    __tree_node_base n35 = {.key = 35};

    n50.left = &n30;
    n50.right = &n70;
    n30.parent = &n50;
    n70.parent = &n50;

    n30.left = &n20;
    n30.right = &n40;
    n20.parent = &n30;
    n40.parent = &n30;

    n40.left = &n35;
    n35.parent = &n40;

    __tree_node_base *root = &n50;

    assert(__tree_find_or_parent(root, 34) == &n35);
    assert(__tree_find_or_parent(root, 36) == &n35);
    assert(__tree_find_or_parent(root, 37) == &n35);
}

static void
test_rotations_with_parent(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n5 = {0};
    __tree_node_base n20 = {0};
    __tree_node_base n15 = {0};
    __tree_node_base n30 = {0};
    __tree_node_base n12 = {0};
    __tree_node_base n17 = {0};

    /*
     * Initial tree:
     *
     *          10
     *         /  \
     *        5    20
     *            /  \
     *           15   30
     *          /  \
     *         12  17
     */

    n10.left = &n5;
    n10.right = &n20;

    n5.parent = &n10;

    n20.parent = &n10;
    n20.left = &n15;
    n20.right = &n30;

    n15.parent = &n20;
    n15.left = &n12;
    n15.right = &n17;

    n30.parent = &n20;

    n12.parent = &n15;
    n17.parent = &n15;

    /*
     * Left rotation at 20.
     */
    __tree_left_rotate(&n20);

    /*
     * Expected:
     *
     *          10
     *         /  \
     *        5    30
     *            /
     *           20
     *          /
     *         15
     *        /  \
     *       12  17
     */

    assert(n10.parent == NULL);

    assert(n10.right == &n30);
    assert(n30.parent == &n10);

    assert(n30.left == &n20);
    assert(n30.right == NULL);

    assert(n20.parent == &n30);
    assert(n20.left == &n15);
    assert(n20.right == NULL);

    assert(n15.parent == &n20);
    assert(n15.left == &n12);
    assert(n15.right == &n17);

    assert(n12.parent == &n15);
    assert(n17.parent == &n15);

    assert(n10.left == &n5);
    assert(n5.parent == &n10);

    /*
     * Right rotation at 30.
     */
    __tree_right_rotate(&n30);

    /*
     * Original tree must be restored.
     */

    assert(n10.parent == NULL);

    assert(n10.right == &n20);
    assert(n20.parent == &n10);

    assert(n20.left == &n15);
    assert(n20.right == &n30);

    assert(n15.parent == &n20);
    assert(n15.left == &n12);
    assert(n15.right == &n17);

    assert(n30.parent == &n20);
    assert(n30.left == NULL);
    assert(n30.right == NULL);

    assert(n12.parent == &n15);
    assert(n17.parent == &n15);

    assert(n10.left == &n5);
    assert(n5.parent == &n10);
}

static void
test_rotations_at_root(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n5 = {0};
    __tree_node_base n20 = {0};
    __tree_node_base n15 = {0};
    __tree_node_base n30 = {0};
    __tree_node_base n12 = {0};
    __tree_node_base n17 = {0};

    /*
     * Initial tree:
     *
     *          10
     *         /  \
     *        5    20
     *            /  \
     *           15   30
     *          /  \
     *         12  17
     */

    n10.left = &n5;
    n10.right = &n20;

    n5.parent = &n10;

    n20.parent = &n10;
    n20.left = &n15;
    n20.right = &n30;

    n15.parent = &n20;
    n15.left = &n12;
    n15.right = &n17;

    n30.parent = &n20;

    n12.parent = &n15;
    n17.parent = &n15;

    __tree_node_base *root = &n10;

    /*
     * Left rotation at root.
     */
    root = __tree_left_rotate(root);

    /*
     * Expected:
     *
     *          20
     *         /  \
     *        10   30
     *       /  \
     *      5    15
     *          /  \
     *         12  17
     */

    assert(root == &n20);
    assert(root->parent == NULL);

    assert(n20.left == &n10);
    assert(n20.right == &n30);

    assert(n10.parent == &n20);
    assert(n10.left == &n5);
    assert(n10.right == &n15);

    assert(n30.parent == &n20);
    assert(n30.left == NULL);
    assert(n30.right == NULL);

    assert(n5.parent == &n10);

    assert(n15.parent == &n10);
    assert(n15.left == &n12);
    assert(n15.right == &n17);

    assert(n12.parent == &n15);
    assert(n17.parent == &n15);

    /*
     * Right rotation at root.
     */
    root = __tree_right_rotate(root);

    /*
     * Original tree must be restored.
     */

    assert(root == &n10);
    assert(root->parent == NULL);

    assert(n10.left == &n5);
    assert(n10.right == &n20);

    assert(n5.parent == &n10);

    assert(n20.parent == &n10);
    assert(n20.left == &n15);
    assert(n20.right == &n30);

    assert(n15.parent == &n20);
    assert(n15.left == &n12);
    assert(n15.right == &n17);

    assert(n30.parent == &n20);
    assert(n30.left == NULL);
    assert(n30.right == NULL);

    assert(n12.parent == &n15);
    assert(n17.parent == &n15);
}

static void
test_find_max_in_left_subtree_single_node(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n5 = {0};

    /*
     *       10
     *      /
     *     5
     */

    n10.left = &n5;
    n5.parent = &n10;

    assert(__tree_find_max_in_left_subtree(&n10) == &n5);
}

static void
test_find_max_in_left_subtree_multiple_nodes(void)
{
    __tree_node_base n20 = {0};
    __tree_node_base n10 = {0};
    __tree_node_base n15 = {0};
    __tree_node_base n12 = {0};
    __tree_node_base n17 = {0};

    /*
     *          20
     *         /
     *        10
     *          \
     *           15
     *          /  \
     *         12  17
     */

    n20.left = &n10;
    n10.parent = &n20;

    n10.right = &n15;
    n15.parent = &n10;

    n15.left = &n12;
    n15.right = &n17;

    n12.parent = &n15;
    n17.parent = &n15;

    assert(__tree_find_max_in_left_subtree(&n20) == &n17);
}

static void
test_find_max_in_left_subtree_no_left_subtree(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n20 = {0};

    /*
     *     10
     *       \
     *        20
     */

    n10.right = &n20;
    n20.parent = &n10;

    assert(__tree_find_max_in_left_subtree(&n10) == NULL);
}

static void
test_find_min_in_right_subtree_single_node(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n20 = {0};

    /*
     *     10
     *       \
     *        20
     */

    n10.right = &n20;
    n20.parent = &n10;

    assert(__tree_find_min_in_right_subtree(&n10) == &n20);
}

static void
test_find_min_in_right_subtree_multiple_nodes(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n20 = {0};
    __tree_node_base n15 = {0};
    __tree_node_base n12 = {0};
    __tree_node_base n17 = {0};

    /*
     *       10
     *         \
     *          20
     *         /
     *        15
     *       /  \
     *      12  17
     */

    n10.right = &n20;
    n20.parent = &n10;

    n20.left = &n15;
    n15.parent = &n20;

    n15.left = &n12;
    n15.right = &n17;

    n12.parent = &n15;
    n17.parent = &n15;

    assert(__tree_find_min_in_right_subtree(&n10) == &n12);
}

static void
test_find_min_in_right_subtree_no_right_subtree(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n5 = {0};

    /*
     *     10
     *    /
     *   5
     */

    n10.left = &n5;
    n5.parent = &n10;

    assert(__tree_find_min_in_right_subtree(&n10) == NULL);
}


static void
test_find_extremes_with_child(void)
{
    __tree_node_base n20 = {0};
    __tree_node_base n10 = {.parent = &n20};
    __tree_node_base n30 = {.parent = &n20};
    __tree_node_base n15 = {.parent = &n10};
    __tree_node_base n25 = {.parent = &n30};
    __tree_node_base n12 = {.parent = &n15};
    __tree_node_base n28 = {.parent = &n25};

    n20.left = &n10;
    n20.right = &n30;
    n10.right = &n15;
    n30.left = &n25;
    n15.left = &n12;
    n25.right = &n28;

    assert(__tree_find_max_in_left_subtree(&n20) == &n15);
    assert(__tree_find_min_in_right_subtree(&n20) == &n25);
    assert(__tree_find_min_in_right_subtree(&n10) == &n12);
    assert(__tree_find_max_in_left_subtree(&n30) == &n28);
}

static void
test_find_extremes_at_leaf(void)
{
    __tree_node_base leaf = {0};
    assert(__tree_find_max_in_left_subtree(&leaf) == NULL);
    assert(__tree_find_min_in_right_subtree(&leaf) == NULL);
}

int
main(void)
{
    test_find_or_parent_empty();
    test_find_or_parent_single_node();
    test_find_or_parent_existing();
    test_find_or_parent_missing();
    test_find_or_parent_deep_missing();
    test_rotations_with_parent();
    test_rotations_at_root();
    test_find_max_in_left_subtree_single_node();
    test_find_max_in_left_subtree_multiple_nodes();
    test_find_max_in_left_subtree_no_left_subtree();
    test_find_min_in_right_subtree_single_node();
    test_find_min_in_right_subtree_multiple_nodes();
    test_find_min_in_right_subtree_no_right_subtree();
    test_find_extremes_with_child();
    test_find_extremes_at_leaf();

    puts("All tree helper tests passed!");
    return 0;
}
