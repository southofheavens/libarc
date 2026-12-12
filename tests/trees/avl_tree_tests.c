#include <trees/avl_tree.h>

#include <assert.h>
#include <stdio.h>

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
    __tree_left_rotate(&n20);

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
    __tree_right_rotate(&n30);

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
test_rotations_at_root(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n5 = {0};
    __tree_node_base n20 = {0};
    __tree_node_base n15 = {0};
    __tree_node_base n30 = {0};
    __tree_node_base n12 = {0};
    __tree_node_base n17 = {0};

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

    __tree_node_base *root = &n10;

    // Left rotation at root.
    root = __tree_left_rotate(root);

    // Expected:
    //
    //          20
    //         /  \
    //        10   30
    //       /  \
    //      5    15
    //          /  \
    //         12  17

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

    // Right rotation at root.
    root = __tree_right_rotate(root);

    // Original tree must be restored.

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
test_avl_tree_helper_find_empty(void)
{
    avl_tree tree = {0};

    assert(__avl_tree_find(&tree, 10) == NULL);
}

static void
test_avl_tree_helper_find_single_node(void)
{
    __avl_tree_node node = {.key = 10};

    avl_tree tree = {0};
    tree.__root = &node;
    tree.__size = 1;

    assert(__avl_tree_find(&tree, 10) == &node);

    /* Missing keys. */
    assert(__avl_tree_find(&tree, 5) == &node);
    assert(__avl_tree_find(&tree, 15) == &node);

    assert(((__avl_tree_node *)(node.node_base.left)) == NULL);
    assert(((__avl_tree_node *)(node.node_base.right)) == NULL);
}

static void
test_avl_tree_helper_find_existing(void)
{
    __avl_tree_node n10 = {.key = 10};
    __avl_tree_node n5  = {.key = 5};
    __avl_tree_node n20 = {.key = 20};
    __avl_tree_node n15 = {.key = 15};
    __avl_tree_node n30 = {.key = 30};

    n10.node_base.left = &n5.node_base;
    n10.node_base.right = &n20.node_base;

    n5.node_base.parent = &n10.node_base;

    n20.node_base.parent = &n10.node_base;
    n20.node_base.left = &n15.node_base;
    n20.node_base.right = &n30.node_base;

    n15.node_base.parent = &n20.node_base;
    n30.node_base.parent = &n20.node_base;

    avl_tree tree = {0};
    tree.__root = &n10;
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

    n10.node_base.left = &n5.node_base;
    n10.node_base.right = &n20.node_base;

    n5.node_base.parent = &n10.node_base;

    n20.node_base.parent = &n10.node_base;
    n20.node_base.left = &n15.node_base;
    n20.node_base.right = &n30.node_base;

    n15.node_base.parent = &n20.node_base;
    n30.node_base.parent = &n20.node_base;

    avl_tree tree = {0};
    tree.__root = &n10;
    tree.__size = 5;

    /* Missing key smaller than minimum. */
    assert(__avl_tree_find(&tree, 3) == &n5);
    assert(((__avl_tree_node *)(n5.node_base.left)) == NULL);

    /* Missing key between 5 and 10. */
    assert(__avl_tree_find(&tree, 7) == &n5);
    assert(((__avl_tree_node *)(n5.node_base.right)) == NULL);

    /* Missing key between 10 and 15. */
    assert(__avl_tree_find(&tree, 12) == &n15);
    assert(((__avl_tree_node *)(n15.node_base.left)) == NULL);

    /* Missing key between 15 and 20. */
    assert(__avl_tree_find(&tree, 17) == &n15);
    assert(((__avl_tree_node *)(n15.node_base.right)) == NULL);

    /* Missing key greater than maximum. */
    assert(__avl_tree_find(&tree, 35) == &n30);
    assert(((__avl_tree_node *)(n30.node_base.right)) == NULL);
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

    n50.node_base.left = &n30.node_base;
    n50.node_base.right = &n70.node_base;
    n30.node_base.parent = &n50.node_base;
    n70.node_base.parent = &n50.node_base;

    n30.node_base.left = &n20.node_base;
    n30.node_base.right = &n40.node_base;
    n20.node_base.parent = &n30.node_base;
    n40.node_base.parent = &n30.node_base;

    n40.node_base.left = &n35.node_base;
    n35.node_base.parent = &n40.node_base;

    avl_tree tree = {0};
    tree.__root = &n50;
    tree.__size = 6;

    assert(__avl_tree_find(&tree, 34) == &n35);
    assert(__avl_tree_find(&tree, 36) == &n35);
    assert(__avl_tree_find(&tree, 37) == &n35);
}

static void
test_avl_tree_insert_left_left(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 2, 20);
    avl_tree_insert(&tree, 1, 10);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 2);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 1);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 3);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->key == 2);
}

static void
test_avl_tree_insert_left_right(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 1, 10);
    avl_tree_insert(&tree, 2, 20);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 2);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 1);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 3);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->key == 2);
}

static void
test_avl_tree_insert_right_right(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 1, 10);
    avl_tree_insert(&tree, 2, 20);
    avl_tree_insert(&tree, 3, 30);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 2);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 1);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 3);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->key == 2);
}

static void
test_avl_tree_insert_right_left(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 1, 10);
    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 2, 20);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 2);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 1);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 3);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->key == 2);
}

static void
test_avl_tree_insert_left_left_subtree(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 20, 200);

    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 2, 20);
    avl_tree_insert(&tree, 1, 10);

    __avl_tree_node *root = tree.__root;
    __avl_tree_node *subtree = ((__avl_tree_node *)(root->node_base.left));

    assert(tree.__size == 5);

    assert(root != NULL);
    assert(root->key == 10);
    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 20);

    assert(subtree != NULL);
    assert(subtree->key == 2);
    assert(subtree->balance == 0);
    assert(((__avl_tree_node *)(subtree->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.left)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(subtree->node_base.left))->key == 1);
    assert(((__avl_tree_node *)(subtree->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.left))->node_base.parent)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(subtree->node_base.right))->key == 3);
    assert(((__avl_tree_node *)(subtree->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.right))->node_base.parent)) == subtree);

    assert(tree.__root->key == 10);
}

static void
test_avl_tree_insert_left_right_subtree(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 20, 200);

    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 1, 10);
    avl_tree_insert(&tree, 2, 20);

    __avl_tree_node *root = tree.__root;
    __avl_tree_node *subtree = ((__avl_tree_node *)(root->node_base.left));

    assert(tree.__size == 5);

    assert(root != NULL);
    assert(root->key == 10);
    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 20);

    assert(subtree != NULL);
    assert(subtree->key == 2);
    assert(subtree->balance == 0);
    assert(((__avl_tree_node *)(subtree->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.left)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(subtree->node_base.left))->key == 1);
    assert(((__avl_tree_node *)(subtree->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.left))->node_base.parent)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(subtree->node_base.right))->key == 3);
    assert(((__avl_tree_node *)(subtree->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.right))->node_base.parent)) == subtree);

    assert(tree.__root->key == 10);
}

static void
test_avl_tree_insert_right_right_subtree(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 20, 200);
    avl_tree_insert(&tree, 10, 100);

    avl_tree_insert(&tree, 30, 300);
    avl_tree_insert(&tree, 40, 400);
    avl_tree_insert(&tree, 50, 500);

    __avl_tree_node *root = tree.__root;
    __avl_tree_node *subtree = ((__avl_tree_node *)(root->node_base.right));

    assert(tree.__size == 5);

    assert(root != NULL);
    assert(root->key == 20);
    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 10);

    assert(subtree != NULL);
    assert(subtree->key == 40);
    assert(subtree->balance == 0);
    assert(((__avl_tree_node *)(subtree->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.right)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(subtree->node_base.left))->key == 30);
    assert(((__avl_tree_node *)(subtree->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.left))->node_base.parent)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(subtree->node_base.right))->key == 50);
    assert(((__avl_tree_node *)(subtree->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.right))->node_base.parent)) == subtree);

    assert(tree.__root->key == 20);
}

static void
test_avl_tree_insert_right_left_subtree(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 20, 200);
    avl_tree_insert(&tree, 10, 100);

    avl_tree_insert(&tree, 30, 300);
    avl_tree_insert(&tree, 50, 500);
    avl_tree_insert(&tree, 40, 400);

    __avl_tree_node *root = tree.__root;
    __avl_tree_node *subtree = ((__avl_tree_node *)(root->node_base.right));

    assert(tree.__size == 5);

    assert(root != NULL);
    assert(root->key == 20);
    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 10);

    assert(subtree != NULL);
    assert(subtree->key == 40);
    assert(subtree->balance == 0);
    assert(((__avl_tree_node *)(subtree->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.right)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(subtree->node_base.left))->key == 30);
    assert(((__avl_tree_node *)(subtree->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.left))->node_base.parent)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(subtree->node_base.right))->key == 50);
    assert(((__avl_tree_node *)(subtree->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.right))->node_base.parent)) == subtree);

    assert(tree.__root->key == 20);
}

static void
test_avl_tree_insert_existing_element(void)
{
    avl_tree tree = {0};

    __avl_tree_node *first = avl_tree_insert(&tree, 10, 100);
    assert(first != NULL);
    assert(first->key == 10);
    assert(first->value == 100);

    __avl_tree_node *second = avl_tree_insert(&tree, 20, 200);
    assert(second != NULL);
    assert(second->key == 20);
    assert(second->value == 200);

    __avl_tree_node *third = avl_tree_insert(&tree, 30, 300);
    assert(third != NULL);
    assert(third->key == 30);
    assert(third->value == 300);

    __avl_tree_node *existing = avl_tree_insert(&tree, 20, 999);
    assert(existing == second);
    assert(avl_tree_find(&tree, 20) == second);
    assert(avl_tree_find(&tree, 25) == NULL);
    assert(existing->key == 20);
    assert(existing->value == 200); 

    assert(tree.__size == 3);
    assert(tree.__root->key == 20);
}

static void
test_avl_tree_insert_right_left_z_minus_one(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 11, 110);
    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 14, 140);
    avl_tree_insert(&tree, 12, 120);
    avl_tree_insert(&tree, 15, 150);
    avl_tree_insert(&tree, 13, 130);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 6);

    assert(root != NULL);
    assert(root->key == 12);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 11);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 1);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 14);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->key == 13);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 15);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(tree.__root->key == 12);
}

static void
test_avl_tree_insert_right_left_z_zero(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 30, 300);
    avl_tree_insert(&tree, 20, 200);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 20);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 10);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 30);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->key == 20);
}

static void
test_avl_tree_insert_right_left_z_plus_one(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 11, 110);
    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 14, 140);
    avl_tree_insert(&tree, 13, 130);
    avl_tree_insert(&tree, 15, 150);
    avl_tree_insert(&tree, 12, 120);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 6);

    assert(root != NULL);
    assert(root->key == 13);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 11);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 14);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == -1);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->key == 12);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 15);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(tree.__root->key == 13);
}

static void
test_avl_tree_insert_left_right_z_minus_one(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 19, 190);
    avl_tree_insert(&tree, 20, 200);
    avl_tree_insert(&tree, 16, 160);
    avl_tree_insert(&tree, 17, 170);
    avl_tree_insert(&tree, 15, 150);
    avl_tree_insert(&tree, 18, 180);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 6);

    assert(root != NULL);
    assert(root->key == 17);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 16);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 1);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 19);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 15);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->key == 18);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(tree.__root->key == 17);
}

static void
test_avl_tree_insert_left_right_z_zero(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 20, 200);
    avl_tree_insert(&tree, 0, 0);
    avl_tree_insert(&tree, 10, 100);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 10);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 0);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 20);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->key == 10);
}

static void
test_avl_tree_insert_left_right_z_plus_one(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 19, 190);
    avl_tree_insert(&tree, 20, 200);
    avl_tree_insert(&tree, 16, 160);
    avl_tree_insert(&tree, 18, 180);
    avl_tree_insert(&tree, 15, 150);
    avl_tree_insert(&tree, 17, 170);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 6);

    assert(root != NULL);
    assert(root->key == 18);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->key == 16);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->key == 19);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == -1);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 15);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->key == 17);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)) != NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(tree.__root->key == 18);
}

static void
test_avl_tree_find_max_in_left_subtree_single_node(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n5 = {0};

    //       10
    //      /
    //     5

    n10.left = &n5;
    n5.parent = &n10;

    assert(__tree_find_max_in_left_subtree(&n10) == &n5);
}

static void
test_avl_tree_find_max_in_left_subtree_multiple_nodes(void)
{
    __tree_node_base n20 = {0};
    __tree_node_base n10 = {0};
    __tree_node_base n15 = {0};
    __tree_node_base n12 = {0};
    __tree_node_base n17 = {0};

    //          20
    //         /
    //        10
    //          \
    //           15
    //          /  \
    //         12  17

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
test_avl_tree_find_max_in_left_subtree_no_left_subtree(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n20 = {0};

    //     10
    //       \
    //        20

    n10.right = &n20;
    n20.parent = &n10;

    assert(__tree_find_max_in_left_subtree(&n10) == NULL);
}

static void
test_avl_tree_find_min_in_right_subtree_single_node(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n20 = {0};

    //     10
    //       \
    //        20

    n10.right = &n20;
    n20.parent = &n10;

    assert(__tree_find_min_in_right_subtree(&n10) == &n20);
}

static void
test_avl_tree_find_min_in_right_subtree_multiple_nodes(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n20 = {0};
    __tree_node_base n15 = {0};
    __tree_node_base n12 = {0};
    __tree_node_base n17 = {0};

    //       10
    //         \
    //          20
    //         /
    //        15
    //       /  \
    //      12  17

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
test_avl_tree_find_min_in_right_subtree_no_right_subtree(void)
{
    __tree_node_base n10 = {0};
    __tree_node_base n5 = {0};

    //     10
    //    /
    //   5

    n10.left = &n5;
    n5.parent = &n10;

    assert(__tree_find_min_in_right_subtree(&n10) == NULL);
}

static void
test_avl_tree_erase_root(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);

    avl_tree_erase(&tree, 10);

    assert(tree.__root == NULL);
}

static void
test_avl_tree_erase_leaf(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);

    avl_tree_erase(&tree, 5);

    assert(tree.__root->key == 10);
    assert(tree.__root->balance == -1);

    assert(((__avl_tree_node *)(tree.__root->node_base.left)) == NULL);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == 0);
}

static void
test_avl_tree_erase_node_with_left_child(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);
    avl_tree_insert(&tree, 3, 30);

    avl_tree_erase(&tree, 5);

    assert(tree.__root->key == 10);
    assert(tree.__root->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.left))->key == 3);
    assert(((__avl_tree_node *)(tree.__root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == 0);
}

static void
test_avl_tree_erase_node_with_right_child(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);
    avl_tree_insert(&tree, 7, 70);

    avl_tree_erase(&tree, 5);

    assert(tree.__root->key == 10);
    assert(tree.__root->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.left))->key == 7);
    assert(((__avl_tree_node *)(tree.__root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == 0);
}

static void
test_avl_tree_erase_root_with_two_children(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);
    avl_tree_insert(&tree, 12, 120);
    avl_tree_insert(&tree, 20, 200);

    avl_tree_erase(&tree, 10);

    assert(tree.__root->key == 12);
    assert(tree.__root->balance == -1);

    assert(((__avl_tree_node *)(tree.__root->node_base.left))->key == 5);
    assert(((__avl_tree_node *)(tree.__root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == -1);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.right))->key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.right))->balance == 0);
}

static void
test_avl_tree_erase_nonexistent_key(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);

    avl_tree_erase(&tree, 20);

    assert(tree.__root->key == 10);
    assert(tree.__root->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.left))->key == 5);
    assert(((__avl_tree_node *)(tree.__root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == 0);
}

static void
test_avl_tree_erase_left_right_rotation(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 50, 50);
    avl_tree_insert(&tree, 20, 20);
    avl_tree_insert(&tree, 80, 80);
    avl_tree_insert(&tree, 10, 10);
    avl_tree_insert(&tree, 35, 35);
    avl_tree_insert(&tree, 70, 70);
    avl_tree_insert(&tree, 30, 30);
    avl_tree_insert(&tree, 40, 40);

    avl_tree_erase(&tree, 70);

    __avl_tree_node *root = tree.__root;

    assert(root->key == 35);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left))->key == 20);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->key == 30);

    assert(((__avl_tree_node *)(root->node_base.right))->key == 50);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->key == 40);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 80);
}

static void
test_avl_tree_erase_right_left_rotation(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 50, 50);
    avl_tree_insert(&tree, 20, 20);
    avl_tree_insert(&tree, 80, 80);
    avl_tree_insert(&tree, 30, 30);
    avl_tree_insert(&tree, 65, 65);
    avl_tree_insert(&tree, 90, 90);
    avl_tree_insert(&tree, 60, 60);
    avl_tree_insert(&tree, 70, 70);

    avl_tree_erase(&tree, 30);

    __avl_tree_node *root = tree.__root;

    assert(root->key == 65);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left))->key == 50);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->key == 60);

    assert(((__avl_tree_node *)(root->node_base.right))->key == 80);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->key == 70);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 90);
}

static void
test_avl_tree_erase_left_right_rotation_in_subtree(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 100, 100);

    avl_tree_insert(&tree, 50, 50);
    avl_tree_insert(&tree, 150, 150);

    avl_tree_insert(&tree, 20, 20);
    avl_tree_insert(&tree, 80, 80);
    avl_tree_insert(&tree, 130, 130);
    avl_tree_insert(&tree, 180, 180);

    avl_tree_insert(&tree, 10, 10);
    avl_tree_insert(&tree, 35, 35);
    avl_tree_insert(&tree, 70, 70);
    avl_tree_insert(&tree, 120, 120);
    avl_tree_insert(&tree, 140, 140);
    avl_tree_insert(&tree, 170, 170);
    avl_tree_insert(&tree, 190, 190);

    avl_tree_insert(&tree, 30, 30);
    avl_tree_insert(&tree, 40, 40);
    avl_tree_insert(&tree, 160, 160);
    avl_tree_insert(&tree, 175, 175);

    avl_tree_erase(&tree, 70);

    __avl_tree_node *root = tree.__root;

    assert(root->key == 100);
    assert(root->balance == -1);

    assert(((__avl_tree_node *)(root->node_base.left))->key == 35);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->key == 30);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->key == 50);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->key == 40);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->key == 80);

    assert(((__avl_tree_node *)(root->node_base.right))->key == 150);
}

static void
test_avl_tree_erase_right_left_rotation_in_subtree(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 100, 100);

    avl_tree_insert(&tree, 150, 150);
    avl_tree_insert(&tree, 50, 50);

    avl_tree_insert(&tree, 180, 180);
    avl_tree_insert(&tree, 120, 120);
    avl_tree_insert(&tree, 70, 70);
    avl_tree_insert(&tree, 20, 20);

    avl_tree_insert(&tree, 190, 190);
    avl_tree_insert(&tree, 165, 165);
    avl_tree_insert(&tree, 130, 130);
    avl_tree_insert(&tree, 80, 80);
    avl_tree_insert(&tree, 60, 60);
    avl_tree_insert(&tree, 30, 30);
    avl_tree_insert(&tree, 10, 10);

    avl_tree_insert(&tree, 170, 170);
    avl_tree_insert(&tree, 160, 160);
    avl_tree_insert(&tree, 40, 40);
    avl_tree_insert(&tree, 25, 25);

    avl_tree_erase(&tree, 130);

    __avl_tree_node *root = tree.__root;

    assert(root->key == 100);
    assert(root->balance == 1);

    assert(((__avl_tree_node *)(root->node_base.left))->key == 50);

    assert(((__avl_tree_node *)(root->node_base.right))->key == 165);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->key == 150);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->key == 120);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->key == 160);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 180);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->key == 170);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->key == 190);
}

static int
__avl_tree_test_check_properties
(
    __avl_tree_node *node,
    __avl_tree_node *parent,
    int min_key,
    int max_key,
    size_t *count
)
{
    if (node == NULL)
    {
        return 0;
    }

    assert(((__avl_tree_node *)(node->node_base.parent)) == parent);
    assert(node->key > min_key);
    assert(node->key < max_key);

    int left_height = __avl_tree_test_check_properties
    (
        ((__avl_tree_node *)(node->node_base.left)),
        node,
        min_key,
        node->key,
        count
    );

    int right_height = __avl_tree_test_check_properties
    (
        ((__avl_tree_node *)(node->node_base.right)),
        node,
        node->key,
        max_key,
        count
    );

    int expected_balance = left_height - right_height;

    assert(node->balance == expected_balance);
    assert(node->balance >= -1);
    assert(node->balance <= 1);

    ++(*count);

    return (left_height > right_height ? left_height : right_height) + 1;
}

static void
test_avl_tree_check_properties(void)
{
    enum { AVL_TEST_NODE_COUNT = 10000 };

    avl_tree tree = {0};

    int keys[AVL_TEST_NODE_COUNT];

    for (int i = 0; i < AVL_TEST_NODE_COUNT; ++i)
    {
        keys[i] = i;
    }

    srand(42);

    for (int i = AVL_TEST_NODE_COUNT - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);

        int tmp = keys[i];
        keys[i] = keys[j];
        keys[j] = tmp;
    }

    for (int i = 0; i < AVL_TEST_NODE_COUNT; ++i)
    {
        avl_tree_insert(&tree, keys[i], keys[i]);
    }

    size_t count = 0;

    __avl_tree_test_check_properties
    (
        tree.__root,
        NULL,
        -1,
        AVL_TEST_NODE_COUNT,
        &count
    );

    assert(count == AVL_TEST_NODE_COUNT);
}

static void
test_avl_tree_erase_check_properties(void)
{
    enum { AVL_TEST_NODE_COUNT = 1000 };

    avl_tree tree = {0};

    int keys[AVL_TEST_NODE_COUNT];

    for (int i = 0; i < AVL_TEST_NODE_COUNT; ++i)
    {
        keys[i] = i;
    }

    srand(42);

    for (int i = AVL_TEST_NODE_COUNT - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);

        int tmp = keys[i];
        keys[i] = keys[j];
        keys[j] = tmp;
    }

    for (int i = 0; i < AVL_TEST_NODE_COUNT; ++i)
    {
        avl_tree_insert(&tree, keys[i], keys[i]);
    }

    for (int i = 0; i < AVL_TEST_NODE_COUNT; ++i)
    {
        avl_tree_erase(&tree, keys[i]);

        size_t count = 0;

        __avl_tree_test_check_properties
        (
            tree.__root,
            NULL,
            -1,
            AVL_TEST_NODE_COUNT,
            &count
        );

        assert(count == (size_t)(AVL_TEST_NODE_COUNT - i - 1));
    }
}

static void
test_avl_tree_insert_check_properties(void)
{
    enum { AVL_TEST_NODE_COUNT = 1000 };

    avl_tree tree = {0};

    int keys[AVL_TEST_NODE_COUNT];

    for (int i = 0; i < AVL_TEST_NODE_COUNT; ++i)
    {
        keys[i] = i;
    }

    srand(42);

    for (int i = AVL_TEST_NODE_COUNT - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);

        int tmp = keys[i];
        keys[i] = keys[j];
        keys[j] = tmp;
    }

    for (int i = 0; i < AVL_TEST_NODE_COUNT; ++i)
    {
        avl_tree_insert(&tree, keys[i], keys[i]);

        size_t count = 0;

        __avl_tree_test_check_properties
        (
            tree.__root,
            NULL,
            -1,
            AVL_TEST_NODE_COUNT,
            &count
        );

        assert(count == (size_t)i + 1);
    }
}

static void
test_avl_tree_erase_left_right_rotation_at_root(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 100, 100);

    avl_tree_insert(&tree, 50, 50);
    avl_tree_insert(&tree, 150, 150);

    avl_tree_insert(&tree, 20, 20);
    avl_tree_insert(&tree, 80, 80);
    avl_tree_insert(&tree, 130, 130);
    avl_tree_insert(&tree, 180, 180);

    avl_tree_insert(&tree, 10, 10);
    avl_tree_insert(&tree, 35, 35);
    avl_tree_insert(&tree, 70, 70);
    avl_tree_insert(&tree, 90, 90);
    avl_tree_insert(&tree, 120, 120);

    avl_tree_insert(&tree, 65, 65);
    avl_tree_insert(&tree, 75, 75);
    avl_tree_insert(&tree, 85, 85);
    avl_tree_insert(&tree, 95, 95);

    avl_tree_erase(&tree, 120);

    __avl_tree_node *root = tree.__root;

    assert(root->key == 80);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left))->key == 50);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.right))->key == 100);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);

    /* Left subtree of 50. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->key == 35);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)));

    /* Right subtree of 50. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->key == 70);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->key == 65);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->key == 75);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)));

    /* Left subtree of 100. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->key == 90);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->key == 85);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->key == 95);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)));

    /* Right subtree of 100. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 150);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->key == 130);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->key == 180);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.left)) == NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.right)) == NULL);
}

static void
test_avl_tree_erase_right_left_rotation_at_root(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 100, 100);

    avl_tree_insert(&tree, 150, 150);
    avl_tree_insert(&tree, 50, 50);

    avl_tree_insert(&tree, 180, 180);
    avl_tree_insert(&tree, 120, 120);
    avl_tree_insert(&tree, 70, 70);
    avl_tree_insert(&tree, 20, 20);

    avl_tree_insert(&tree, 190, 190);
    avl_tree_insert(&tree, 165, 165);
    avl_tree_insert(&tree, 130, 130);
    avl_tree_insert(&tree, 110, 110);
    avl_tree_insert(&tree, 80, 80);

    avl_tree_insert(&tree, 135, 135);
    avl_tree_insert(&tree, 125, 125);
    avl_tree_insert(&tree, 115, 115);
    avl_tree_insert(&tree, 105, 105);

    avl_tree_erase(&tree, 80);

    __avl_tree_node *root = tree.__root;

    assert(root->key == 120);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left))->key == 100);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.right))->key == 150);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);

    /* Left subtree of 100. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->key == 50);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->key == 70);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)));

    /* Right subtree of 100. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->key == 110);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->key == 105);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->key == 115);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)));

    /* Left subtree of 150. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->key == 130);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->key == 125);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->key == 135);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)));

    /* Right subtree of 150. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->key == 180);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->key == 165);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->key == 190);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.left)) == NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.right)) == NULL);
}

int
main(void)
{
    test_rotations_with_parent();
    test_rotations_at_root();
    test_avl_tree_helper_find_empty();
    test_avl_tree_helper_find_single_node();
    test_avl_tree_helper_find_existing();
    test_avl_tree_helper_find_missing();
    test_avl_tree_helper_find_deep_missing();
    test_avl_tree_insert_left_left();
    test_avl_tree_insert_left_right();
    test_avl_tree_insert_right_right();
    test_avl_tree_insert_right_left();
    test_avl_tree_insert_left_left_subtree();
    test_avl_tree_insert_left_right_subtree();
    test_avl_tree_insert_right_right_subtree();
    test_avl_tree_insert_right_left_subtree();
    test_avl_tree_insert_existing_element();
    test_avl_tree_insert_right_left_z_minus_one();
    test_avl_tree_insert_right_left_z_zero();
    test_avl_tree_insert_right_left_z_plus_one();
    test_avl_tree_insert_left_right_z_minus_one();
    test_avl_tree_insert_left_right_z_zero();
    test_avl_tree_insert_left_right_z_plus_one();
    test_avl_tree_find_max_in_left_subtree_single_node();
    test_avl_tree_find_max_in_left_subtree_multiple_nodes();
    test_avl_tree_find_max_in_left_subtree_no_left_subtree();
    test_avl_tree_find_min_in_right_subtree_single_node();
    test_avl_tree_find_min_in_right_subtree_multiple_nodes();
    test_avl_tree_find_min_in_right_subtree_no_right_subtree();
    test_avl_tree_erase_root();
    test_avl_tree_erase_leaf();
    test_avl_tree_erase_node_with_left_child();
    test_avl_tree_erase_node_with_right_child();
    test_avl_tree_erase_root_with_two_children();
    test_avl_tree_erase_nonexistent_key();
    test_avl_tree_erase_left_right_rotation();    
    test_avl_tree_erase_right_left_rotation();
    test_avl_tree_erase_left_right_rotation_in_subtree();
    test_avl_tree_erase_right_left_rotation_in_subtree();
    test_avl_tree_check_properties();
    test_avl_tree_erase_check_properties();
    test_avl_tree_insert_check_properties();
    test_avl_tree_erase_left_right_rotation_at_root();
    test_avl_tree_erase_right_left_rotation_at_root();

    puts("All tests are passed");
    return EXIT_SUCCESS;
}
