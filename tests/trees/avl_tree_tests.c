#include <trees/avl_tree.h>

#include <assert.h>
#include <stdio.h>

static void
test_rotations_with_parent(void)
{
    __avl_tree_node n10 = {0};
    __avl_tree_node n5 = {0};
    __avl_tree_node n20 = {0};
    __avl_tree_node n15 = {0};
    __avl_tree_node n30 = {0};
    __avl_tree_node n12 = {0};
    __avl_tree_node n17 = {0};

    // Initial tree:
    //
    //          10
    //         /  \
    //        5    20
    //            /  \
    //           15   30
    //          /  \
    //         12  17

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

    // Left rotation at 20.
    __left_rotate(&n20);

    // Expected:
    //
    //          10
    //         /  \
    //        5    30
    //            /
    //           20
    //          /
    //         15
    //        /  \
    //       12  17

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

    // Right rotation at 30.
    __right_rotate(&n30);

    // Original tree must be restored.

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
test_avl_tree_helper_find_empty(void)
{
    avl_tree tree = {0};

    assert(__avl_tree_find(&tree, 10) == NULL);
    assert(__avl_tree_find(NULL, 10) == NULL);
}

static void
test_avl_tree_helper_find_single_node(void)
{
    __avl_tree_node node = {.key = 10};

    avl_tree tree = {0};
    tree.__sentinel.root = &node;
    tree.__sentinel.left = &node;
    tree.__sentinel.right = &node;
    tree.__size = 1;

    assert(__avl_tree_find(&tree, 10) == &node);

    /* Missing keys. */
    assert(__avl_tree_find(&tree, 5) == &node);
    assert(__avl_tree_find(&tree, 15) == &node);

    assert(node.left == NULL);
    assert(node.right == NULL);
}

static void
test_avl_tree_helper_find_existing(void)
{
    __avl_tree_node n10 = {.key = 10};
    __avl_tree_node n5  = {.key = 5};
    __avl_tree_node n20 = {.key = 20};
    __avl_tree_node n15 = {.key = 15};
    __avl_tree_node n30 = {.key = 30};

    n10.left = &n5;
    n10.right = &n20;

    n5.parent = &n10;

    n20.parent = &n10;
    n20.left = &n15;
    n20.right = &n30;

    n15.parent = &n20;
    n30.parent = &n20;

    avl_tree tree = {0};
    tree.__sentinel.root = &n10;
    tree.__sentinel.left = &n5;
    tree.__sentinel.right = &n30;
    tree.__size = 5;

    assert(__avl_tree_find(&tree, 10) == &n10);
    assert(__avl_tree_find(&tree, 5) == &n5);
    assert(__avl_tree_find(&tree, 20) == &n20);
    assert(__avl_tree_find(&tree, 15) == &n15);
    assert(__avl_tree_find(&tree, 30) == &n30);
}

static void
test_avl_tree_helper_find_missing(void)
{
    __avl_tree_node n10 = {.key = 10};
    __avl_tree_node n5  = {.key = 5};
    __avl_tree_node n20 = {.key = 20};
    __avl_tree_node n15 = {.key = 15};
    __avl_tree_node n30 = {.key = 30};

    n10.left = &n5;
    n10.right = &n20;

    n5.parent = &n10;

    n20.parent = &n10;
    n20.left = &n15;
    n20.right = &n30;

    n15.parent = &n20;
    n30.parent = &n20;

    avl_tree tree = {0};
    tree.__sentinel.root = &n10;
    tree.__sentinel.left = &n5;
    tree.__sentinel.right = &n30;
    tree.__size = 5;

    /* Missing key smaller than minimum. */
    assert(__avl_tree_find(&tree, 3) == &n5);
    assert(n5.left == NULL);

    /* Missing key between 5 and 10. */
    assert(__avl_tree_find(&tree, 7) == &n5);
    assert(n5.right == NULL);

    /* Missing key between 10 and 15. */
    assert(__avl_tree_find(&tree, 12) == &n15);
    assert(n15.left == NULL);

    /* Missing key between 15 and 20. */
    assert(__avl_tree_find(&tree, 17) == &n15);
    assert(n15.right == NULL);

    /* Missing key greater than maximum. */
    assert(__avl_tree_find(&tree, 35) == &n30);
    assert(n30.right == NULL);
}

static void
test_avl_tree_helper_find_deep_missing(void)
{
    __avl_tree_node n50 = {.key = 50};
    __avl_tree_node n30 = {.key = 30};
    __avl_tree_node n70 = {.key = 70};
    __avl_tree_node n20 = {.key = 20};
    __avl_tree_node n40 = {.key = 40};
    __avl_tree_node n35 = {.key = 35};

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

    avl_tree tree = {0};
    tree.__sentinel.root = &n50;
    tree.__sentinel.left = &n20;
    tree.__sentinel.right = &n70;
    tree.__size = 6;

    assert(__avl_tree_find(&tree, 34) == &n35);
    assert(__avl_tree_find(&tree, 36) == &n35);
    assert(__avl_tree_find(&tree, 37) == &n35);
}

int 
main(void)
{
    test_rotations_with_parent();
    test_avl_tree_helper_find_empty();
    test_avl_tree_helper_find_single_node();
    test_avl_tree_helper_find_existing();
    test_avl_tree_helper_find_missing();
    test_avl_tree_helper_find_deep_missing();

    puts("All tests are passed");
    return EXIT_SUCCESS;
}
