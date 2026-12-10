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
test_rotations_at_root(void)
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

    __avl_tree_node *root = &n10;

    // Left rotation at root.
    root = __left_rotate(root);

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
    root = __right_rotate(root);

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

static void
test_avl_tree_insert_left_left(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 2, 20);
    avl_tree_insert(&tree, 1, 10);

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 2);
    assert(root->balance == 0);

    assert(root->left != NULL);
    assert(root->left->key == 1);
    assert(root->left->balance == 0);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 3);
    assert(root->right->balance == 0);
    assert(root->right->parent == root);

    assert(tree.__sentinel.root->key == 2);
    assert(tree.__sentinel.left == root->left);
    assert(tree.__sentinel.right == root->right);
}

static void
test_avl_tree_insert_left_right(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 1, 10);
    avl_tree_insert(&tree, 2, 20);

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 2);
    assert(root->balance == 0);

    assert(root->left != NULL);
    assert(root->left->key == 1);
    assert(root->left->balance == 0);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 3);
    assert(root->right->balance == 0);
    assert(root->right->parent == root);

    assert(tree.__sentinel.root->key == 2);
    assert(tree.__sentinel.left == root->left);
    assert(tree.__sentinel.right == root->right);
}

static void
test_avl_tree_insert_right_right(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 1, 10);
    avl_tree_insert(&tree, 2, 20);
    avl_tree_insert(&tree, 3, 30);

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 2);
    assert(root->balance == 0);

    assert(root->left != NULL);
    assert(root->left->key == 1);
    assert(root->left->balance == 0);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 3);
    assert(root->right->balance == 0);
    assert(root->right->parent == root);

    assert(tree.__sentinel.root->key == 2);
    assert(tree.__sentinel.left == root->left);
    assert(tree.__sentinel.right == root->right);
}

static void
test_avl_tree_insert_right_left(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 1, 10);
    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 2, 20);

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 2);
    assert(root->balance == 0);

    assert(root->left != NULL);
    assert(root->left->key == 1);
    assert(root->left->balance == 0);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 3);
    assert(root->right->balance == 0);
    assert(root->right->parent == root);

    assert(tree.__sentinel.root->key == 2);
    assert(tree.__sentinel.left == root->left);
    assert(tree.__sentinel.right == root->right);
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

    __avl_tree_node *root = tree.__sentinel.root;
    __avl_tree_node *subtree = root->left;

    assert(tree.__size == 5);

    assert(root != NULL);
    assert(root->key == 10);
    assert(root->right != NULL);
    assert(root->right->key == 20);

    assert(subtree != NULL);
    assert(subtree->key == 2);
    assert(subtree->balance == 0);
    assert(subtree->parent == root);
    assert(root->left == subtree);

    assert(subtree->left != NULL);
    assert(subtree->left->key == 1);
    assert(subtree->left->balance == 0);
    assert(subtree->left->parent == subtree);

    assert(subtree->right != NULL);
    assert(subtree->right->key == 3);
    assert(subtree->right->balance == 0);
    assert(subtree->right->parent == subtree);

    assert(tree.__sentinel.root->key == 10);
    assert(tree.__sentinel.left == subtree->left);
    assert(tree.__sentinel.right == root->right);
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

    __avl_tree_node *root = tree.__sentinel.root;
    __avl_tree_node *subtree = root->left;

    assert(tree.__size == 5);

    assert(root != NULL);
    assert(root->key == 10);
    assert(root->right != NULL);
    assert(root->right->key == 20);

    assert(subtree != NULL);
    assert(subtree->key == 2);
    assert(subtree->balance == 0);
    assert(subtree->parent == root);
    assert(root->left == subtree);

    assert(subtree->left != NULL);
    assert(subtree->left->key == 1);
    assert(subtree->left->balance == 0);
    assert(subtree->left->parent == subtree);

    assert(subtree->right != NULL);
    assert(subtree->right->key == 3);
    assert(subtree->right->balance == 0);
    assert(subtree->right->parent == subtree);

    assert(tree.__sentinel.root->key == 10);
    assert(tree.__sentinel.left == subtree->left);
    assert(tree.__sentinel.right == root->right);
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

    __avl_tree_node *root = tree.__sentinel.root;
    __avl_tree_node *subtree = root->right;

    assert(tree.__size == 5);

    assert(root != NULL);
    assert(root->key == 20);
    assert(root->left != NULL);
    assert(root->left->key == 10);

    assert(subtree != NULL);
    assert(subtree->key == 40);
    assert(subtree->balance == 0);
    assert(subtree->parent == root);
    assert(root->right == subtree);

    assert(subtree->left != NULL);
    assert(subtree->left->key == 30);
    assert(subtree->left->balance == 0);
    assert(subtree->left->parent == subtree);

    assert(subtree->right != NULL);
    assert(subtree->right->key == 50);
    assert(subtree->right->balance == 0);
    assert(subtree->right->parent == subtree);

    assert(tree.__sentinel.root->key == 20);
    assert(tree.__sentinel.left == root->left);
    assert(tree.__sentinel.right == subtree->right);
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

    __avl_tree_node *root = tree.__sentinel.root;
    __avl_tree_node *subtree = root->right;

    assert(tree.__size == 5);

    assert(root != NULL);
    assert(root->key == 20);
    assert(root->left != NULL);
    assert(root->left->key == 10);

    assert(subtree != NULL);
    assert(subtree->key == 40);
    assert(subtree->balance == 0);
    assert(subtree->parent == root);
    assert(root->right == subtree);

    assert(subtree->left != NULL);
    assert(subtree->left->key == 30);
    assert(subtree->left->balance == 0);
    assert(subtree->left->parent == subtree);

    assert(subtree->right != NULL);
    assert(subtree->right->key == 50);
    assert(subtree->right->balance == 0);
    assert(subtree->right->parent == subtree);

    assert(tree.__sentinel.root->key == 20);
    assert(tree.__sentinel.left == root->left);
    assert(tree.__sentinel.right == subtree->right);
}

static void
test_avl_tree_insert_existing_element(void)
{
    avl_tree tree = {0};

    avl_tree_iterator first = avl_tree_insert(&tree, 10, 100);
    assert(first.__node != NULL);
    assert(first.__node->key == 10);
    assert(first.__node->value == 100);

    avl_tree_iterator second = avl_tree_insert(&tree, 20, 200);
    assert(second.__node != NULL);
    assert(second.__node->key == 20);
    assert(second.__node->value == 200);

    avl_tree_iterator third = avl_tree_insert(&tree, 30, 300);
    assert(third.__node != NULL);
    assert(third.__node->key == 30);
    assert(third.__node->value == 300);

    avl_tree_iterator existing = avl_tree_insert(&tree, 20, 999);
    assert(existing.__node != NULL);
    assert(existing.__node->key == 20);
    assert(existing.__node->value == 200); 

    assert(tree.__size == 3);
    assert(tree.__sentinel.root->key == 20);
    assert(tree.__sentinel.left == first.__node);
    assert(tree.__sentinel.right == third.__node);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 6);

    assert(root != NULL);
    assert(root->key == 12);
    assert(root->balance == 0);
    assert(root->parent == NULL);

    assert(root->left != NULL);
    assert(root->left->key == 11);
    assert(root->left->balance == 1);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 14);
    assert(root->right->balance == 0);
    assert(root->right->parent == root);

    assert(root->left->left != NULL);
    assert(root->left->left->key == 10);
    assert(root->left->left->balance == 0);
    assert(root->left->left->parent == root->left);

    assert(root->right->left != NULL);
    assert(root->right->left->key == 13);
    assert(root->right->left->balance == 0);
    assert(root->right->left->parent == root->right);

    assert(root->right->right != NULL);
    assert(root->right->right->key == 15);
    assert(root->right->right->balance == 0);
    assert(root->right->right->parent == root->right);

    assert(tree.__sentinel.root->key == 12);
    assert(tree.__sentinel.left == root->left->left);
    assert(tree.__sentinel.right == root->right->right);
}

static void
test_avl_tree_insert_right_left_z_zero(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 30, 300);
    avl_tree_insert(&tree, 20, 200);

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 20);
    assert(root->balance == 0);
    assert(root->parent == NULL);

    assert(root->left != NULL);
    assert(root->left->key == 10);
    assert(root->left->balance == 0);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 30);
    assert(root->right->balance == 0);
    assert(root->right->parent == root);

    assert(tree.__sentinel.root->key == 20);
    assert(tree.__sentinel.left == root->left);
    assert(tree.__sentinel.right == root->right);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 6);

    assert(root != NULL);
    assert(root->key == 13);
    assert(root->balance == 0);
    assert(root->parent == NULL);

    assert(root->left != NULL);
    assert(root->left->key == 11);
    assert(root->left->balance == 0);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 14);
    assert(root->right->balance == -1);
    assert(root->right->parent == root);

    assert(root->left->left != NULL);
    assert(root->left->left->key == 10);
    assert(root->left->left->balance == 0);
    assert(root->left->left->parent == root->left);

    assert(root->left->right != NULL);
    assert(root->left->right->key == 12);
    assert(root->left->right->balance == 0);
    assert(root->left->right->parent == root->left);

    assert(root->right->right != NULL);
    assert(root->right->right->key == 15);
    assert(root->right->right->balance == 0);
    assert(root->right->right->parent == root->right);

    assert(tree.__sentinel.root->key == 13);
    assert(tree.__sentinel.left == root->left->left);
    assert(tree.__sentinel.right == root->right->right);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 6);

    assert(root != NULL);
    assert(root->key == 17);
    assert(root->balance == 0);
    assert(root->parent == NULL);

    assert(root->left != NULL);
    assert(root->left->key == 16);
    assert(root->left->balance == 1);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 19);
    assert(root->right->balance == 0);
    assert(root->right->parent == root);

    assert(root->left->left != NULL);
    assert(root->left->left->key == 15);
    assert(root->left->left->balance == 0);
    assert(root->left->left->parent == root->left);

    assert(root->right->left != NULL);
    assert(root->right->left->key == 18);
    assert(root->right->left->balance == 0);
    assert(root->right->left->parent == root->right);

    assert(root->right->right != NULL);
    assert(root->right->right->key == 20);
    assert(root->right->right->balance == 0);
    assert(root->right->right->parent == root->right);

    assert(tree.__sentinel.root->key == 17);
    assert(tree.__sentinel.left == root->left->left);
    assert(tree.__sentinel.right == root->right->right);
}

static void
test_avl_tree_insert_left_right_z_zero(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 20, 200);
    avl_tree_insert(&tree, 0, 0);
    avl_tree_insert(&tree, 10, 100);

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 3);

    assert(root != NULL);
    assert(root->key == 10);
    assert(root->balance == 0);
    assert(root->parent == NULL);

    assert(root->left != NULL);
    assert(root->left->key == 0);
    assert(root->left->balance == 0);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 20);
    assert(root->right->balance == 0);
    assert(root->right->parent == root);

    assert(tree.__sentinel.root->key == 10);
    assert(tree.__sentinel.left == root->left);
    assert(tree.__sentinel.right == root->right);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(tree.__size == 6);

    assert(root != NULL);
    assert(root->key == 18);
    assert(root->balance == 0);
    assert(root->parent == NULL);

    assert(root->left != NULL);
    assert(root->left->key == 16);
    assert(root->left->balance == 0);
    assert(root->left->parent == root);

    assert(root->right != NULL);
    assert(root->right->key == 19);
    assert(root->right->balance == -1);
    assert(root->right->parent == root);

    assert(root->left->left != NULL);
    assert(root->left->left->key == 15);
    assert(root->left->left->balance == 0);
    assert(root->left->left->parent == root->left);

    assert(root->left->right != NULL);
    assert(root->left->right->key == 17);
    assert(root->left->right->balance == 0);
    assert(root->left->right->parent == root->left);

    assert(root->right->right != NULL);
    assert(root->right->right->key == 20);
    assert(root->right->right->balance == 0);
    assert(root->right->right->parent == root->right);

    assert(tree.__sentinel.root->key == 18);
    assert(tree.__sentinel.left == root->left->left);
    assert(tree.__sentinel.right == root->right->right);
}

static void
test_avl_tree_find_max_in_left_subtree_single_node(void)
{
    __avl_tree_node n10 = {0};
    __avl_tree_node n5 = {0};

    //       10
    //      /
    //     5

    n10.left = &n5;
    n5.parent = &n10;

    assert(__avl_tree_find_max_in_left_subtree(&n10) == &n5);
}

static void
test_avl_tree_find_max_in_left_subtree_multiple_nodes(void)
{
    __avl_tree_node n20 = {0};
    __avl_tree_node n10 = {0};
    __avl_tree_node n15 = {0};
    __avl_tree_node n12 = {0};
    __avl_tree_node n17 = {0};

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

    assert(__avl_tree_find_max_in_left_subtree(&n20) == &n17);
}

static void
test_avl_tree_find_max_in_left_subtree_no_left_subtree(void)
{
    __avl_tree_node n10 = {0};
    __avl_tree_node n20 = {0};

    //     10
    //       \
    //        20

    n10.right = &n20;
    n20.parent = &n10;

    assert(__avl_tree_find_max_in_left_subtree(&n10) == NULL);
}

static void
test_avl_tree_find_min_in_right_subtree_single_node(void)
{
    __avl_tree_node n10 = {0};
    __avl_tree_node n20 = {0};

    //     10
    //       \
    //        20

    n10.right = &n20;
    n20.parent = &n10;

    assert(__avl_tree_find_min_in_right_subtree(&n10) == &n20);
}

static void
test_avl_tree_find_min_in_right_subtree_multiple_nodes(void)
{
    __avl_tree_node n10 = {0};
    __avl_tree_node n20 = {0};
    __avl_tree_node n15 = {0};
    __avl_tree_node n12 = {0};
    __avl_tree_node n17 = {0};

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

    assert(__avl_tree_find_min_in_right_subtree(&n10) == &n12);
}

static void
test_avl_tree_find_min_in_right_subtree_no_right_subtree(void)
{
    __avl_tree_node n10 = {0};
    __avl_tree_node n5 = {0};

    //     10
    //    /
    //   5

    n10.left = &n5;
    n5.parent = &n10;

    assert(__avl_tree_find_min_in_right_subtree(&n10) == NULL);
}

static void
test_avl_tree_erase_root(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);

    avl_tree_erase(&tree, 10);

    assert(tree.__sentinel.root == NULL);
}

static void
test_avl_tree_erase_leaf(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);

    avl_tree_erase(&tree, 5);

    assert(tree.__sentinel.root->key == 10);
    assert(tree.__sentinel.root->balance == -1);

    assert(tree.__sentinel.root->left == NULL);

    assert(tree.__sentinel.root->right->key == 15);
    assert(tree.__sentinel.root->right->balance == 0);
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

    assert(tree.__sentinel.root->key == 10);
    assert(tree.__sentinel.root->balance == 0);

    assert(tree.__sentinel.root->left->key == 3);
    assert(tree.__sentinel.root->left->balance == 0);

    assert(tree.__sentinel.root->right->key == 15);
    assert(tree.__sentinel.root->right->balance == 0);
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

    assert(tree.__sentinel.root->key == 10);
    assert(tree.__sentinel.root->balance == 0);

    assert(tree.__sentinel.root->left->key == 7);
    assert(tree.__sentinel.root->left->balance == 0);

    assert(tree.__sentinel.root->right->key == 15);
    assert(tree.__sentinel.root->right->balance == 0);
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

    assert(tree.__sentinel.root->key == 12);
    assert(tree.__sentinel.root->balance == -1);

    assert(tree.__sentinel.root->left->key == 5);
    assert(tree.__sentinel.root->left->balance == 0);

    assert(tree.__sentinel.root->right->key == 15);
    assert(tree.__sentinel.root->right->balance == -1);

    assert(tree.__sentinel.root->right->right->key == 20);
    assert(tree.__sentinel.root->right->right->balance == 0);
}

static void
test_avl_tree_erase_nonexistent_key(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);

    avl_tree_erase(&tree, 20);

    assert(tree.__sentinel.root->key == 10);
    assert(tree.__sentinel.root->balance == 0);

    assert(tree.__sentinel.root->left->key == 5);
    assert(tree.__sentinel.root->left->balance == 0);

    assert(tree.__sentinel.root->right->key == 15);
    assert(tree.__sentinel.root->right->balance == 0);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(root->key == 35);
    assert(root->balance == 0);

    assert(root->left->key == 20);
    assert(root->left->balance == 0);
    assert(root->left->left->key == 10);
    assert(root->left->right->key == 30);

    assert(root->right->key == 50);
    assert(root->right->balance == 0);
    assert(root->right->left->key == 40);
    assert(root->right->right->key == 80);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(root->key == 65);
    assert(root->balance == 0);

    assert(root->left->key == 50);
    assert(root->left->balance == 0);
    assert(root->left->left->key == 20);
    assert(root->left->right->key == 60);

    assert(root->right->key == 80);
    assert(root->right->balance == 0);
    assert(root->right->left->key == 70);
    assert(root->right->right->key == 90);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(root->key == 100);
    assert(root->balance == -1);

    assert(root->left->key == 35);
    assert(root->left->balance == 0);

    assert(root->left->left->key == 20);
    assert(root->left->left->balance == 0);
    assert(root->left->left->left->key == 10);
    assert(root->left->left->right->key == 30);

    assert(root->left->right->key == 50);
    assert(root->left->right->balance == 0);
    assert(root->left->right->left->key == 40);
    assert(root->left->right->right->key == 80);

    assert(root->right->key == 150);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(root->key == 100);
    assert(root->balance == 1);

    assert(root->left->key == 50);

    assert(root->right->key == 165);
    assert(root->right->balance == 0);

    assert(root->right->left->key == 150);
    assert(root->right->left->balance == 0);
    assert(root->right->left->left->key == 120);
    assert(root->right->left->right->key == 160);

    assert(root->right->right->key == 180);
    assert(root->right->right->balance == 0);
    assert(root->right->right->left->key == 170);
    assert(root->right->right->right->key == 190);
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

    assert(node->parent == parent);
    assert(node->key > min_key);
    assert(node->key < max_key);

    int left_height = __avl_tree_test_check_properties
    (
        node->left,
        node,
        min_key,
        node->key,
        count
    );

    int right_height = __avl_tree_test_check_properties
    (
        node->right,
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
        tree.__sentinel.root,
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
            tree.__sentinel.root,
            NULL,
            -1,
            AVL_TEST_NODE_COUNT,
            &count
        );

        assert(count == AVL_TEST_NODE_COUNT - i - 1);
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
            tree.__sentinel.root,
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(root->key == 80);
    assert(root->parent == NULL);
    assert(root->balance == 0);

    assert(root->left->key == 50);
    assert(root->left->parent == root);
    assert(root->left->balance == 0);

    assert(root->right->key == 100);
    assert(root->right->parent == root);
    assert(root->right->balance == 0);

    /* Left subtree of 50. */

    assert(root->left->left->key == 20);
    assert(root->left->left->parent == root->left);
    assert(root->left->left->balance == 0);

    assert(root->left->left->left->key == 10);
    assert(root->left->left->left->parent == root->left->left);

    assert(root->left->left->right->key == 35);
    assert(root->left->left->right->parent == root->left->left);

    /* Right subtree of 50. */

    assert(root->left->right->key == 70);
    assert(root->left->right->parent == root->left);
    assert(root->left->right->balance == 0);

    assert(root->left->right->left->key == 65);
    assert(root->left->right->left->parent == root->left->right);

    assert(root->left->right->right->key == 75);
    assert(root->left->right->right->parent == root->left->right);

    /* Left subtree of 100. */

    assert(root->right->left->key == 90);
    assert(root->right->left->parent == root->right);
    assert(root->right->left->balance == 0);

    assert(root->right->left->left->key == 85);
    assert(root->right->left->left->parent == root->right->left);

    assert(root->right->left->right->key == 95);
    assert(root->right->left->right->parent == root->right->left);

    /* Right subtree of 100. */

    assert(root->right->right->key == 150);
    assert(root->right->right->parent == root->right);
    assert(root->right->right->balance == 0);

    assert(root->right->right->left->key == 130);
    assert(root->right->right->left->parent == root->right->right);
    assert(root->right->right->left->balance == 0);

    assert(root->right->right->right->key == 180);
    assert(root->right->right->right->parent == root->right->right);

    assert(root->right->right->left->left == NULL);
    assert(root->right->right->left->right == NULL);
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

    __avl_tree_node *root = tree.__sentinel.root;

    assert(root->key == 120);
    assert(root->parent == NULL);
    assert(root->balance == 0);

    assert(root->left->key == 100);
    assert(root->left->parent == root);
    assert(root->left->balance == 0);

    assert(root->right->key == 150);
    assert(root->right->parent == root);
    assert(root->right->balance == 0);

    /* Left subtree of 100. */

    assert(root->left->left->key == 50);
    assert(root->left->left->parent == root->left);
    assert(root->left->left->balance == 0);

    assert(root->left->left->left->key == 20);
    assert(root->left->left->left->parent == root->left->left);

    assert(root->left->left->right->key == 70);
    assert(root->left->left->right->parent == root->left->left);

    /* Right subtree of 100. */

    assert(root->left->right->key == 110);
    assert(root->left->right->parent == root->left);
    assert(root->left->right->balance == 0);

    assert(root->left->right->left->key == 105);
    assert(root->left->right->left->parent == root->left->right);

    assert(root->left->right->right->key == 115);
    assert(root->left->right->right->parent == root->left->right);

    /* Left subtree of 150. */

    assert(root->right->left->key == 130);
    assert(root->right->left->parent == root->right);
    assert(root->right->left->balance == 0);

    assert(root->right->left->left->key == 125);
    assert(root->right->left->left->parent == root->right->left);

    assert(root->right->left->right->key == 135);
    assert(root->right->left->right->parent == root->right->left);

    /* Right subtree of 150. */

    assert(root->right->right->key == 180);
    assert(root->right->right->parent == root->right);
    assert(root->right->right->balance == 0);

    assert(root->right->right->left->key == 165);
    assert(root->right->right->left->parent == root->right->right);

    assert(root->right->right->right->key == 190);
    assert(root->right->right->right->parent == root->right->right);

    assert(root->left->left->right->left == NULL);
    assert(root->left->left->right->right == NULL);
}

static void
assert_avl_tree_sentinel
(
    const avl_tree *tree,
    const int *left_key,
    const int *right_key
)
{
    if (tree->__size == 0)
    {
        assert(tree->__sentinel.root == NULL);
        assert(tree->__sentinel.left == NULL);
        assert(tree->__sentinel.right == NULL);

        return;
    }

    assert(tree->__sentinel.root != NULL);
    assert(tree->__sentinel.left != NULL);
    assert(tree->__sentinel.right != NULL);

    assert(tree->__sentinel.root->parent == NULL);

    assert(tree->__sentinel.left->left == NULL);
    assert(tree->__sentinel.right->right == NULL);

    assert(tree->__sentinel.left->key == *left_key);
    assert(tree->__sentinel.right->key == *right_key);
}

static void
test_avl_tree_insert_sentinel(void)
{
    avl_tree tree = {0};

    int left;
    int right;

    assert_avl_tree_sentinel(&tree, NULL, NULL);

    avl_tree_insert(&tree, 10, 10);

    left = 10;
    right = 10;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_insert(&tree, 50, 50);

    left = 10;
    right = 50;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_insert(&tree, 1, 1);

    left = 1;
    right = 50;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_insert(&tree, 30, 30);

    left = 1;
    right = 50;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_insert(&tree, 70, 70);

    left = 1;
    right = 70;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_insert(&tree, -10, -10);

    left = -10;
    right = 70;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_insert(&tree, 100, 100);

    left = -10;
    right = 100;
    assert_avl_tree_sentinel(&tree, &left, &right);
}

static void
test_avl_tree_erase_sentinel(void)
{
    avl_tree tree = {0};

    int left;
    int right;

    avl_tree_insert(&tree, 10, 10);
    avl_tree_insert(&tree, 50, 50);
    avl_tree_insert(&tree, 1, 1);
    avl_tree_insert(&tree, 30, 30);
    avl_tree_insert(&tree, 70, 70);

    left = 1;
    right = 70;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_erase(&tree, 1);

    left = 10;
    right = 70;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_erase(&tree, 70);

    left = 10;
    right = 50;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_erase(&tree, 30);

    left = 10;
    right = 50;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_erase(&tree, 10);

    left = 50;
    right = 50;
    assert_avl_tree_sentinel(&tree, &left, &right);

    avl_tree_erase(&tree, 50);

    assert_avl_tree_sentinel(&tree, NULL, NULL);
}

// TODO тест на end-итератор (что можно сдвинуть его назад и он начнет указывать на last)
// TODO тест на проверку что итераторы принадлежат разным деревьям
// TODO тест на сентинелы во вставке и удалении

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
    test_avl_tree_insert_sentinel();
    test_avl_tree_erase_sentinel();

    puts("All tests are passed");
    return EXIT_SUCCESS;
}
