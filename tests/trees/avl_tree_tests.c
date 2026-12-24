#include <trees/avl_tree.h>

#include <iso646.h>
#include <assert.h>
#include <stdio.h>
#include <time.h>

#include "tree_sequences.h"

static void
test_avl_tree_insert_left_left(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 3, 30);
    avl_tree_insert(&tree, 2, 20);
    avl_tree_insert(&tree, 1, 10);

    __avl_tree_node *root = tree.__root;

    assert(tree.__size == 3);

    assert(root not_eq NULL);
    assert(root->node_base.key == 2);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 1);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 3);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->node_base.key == 2);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 2);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 1);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 3);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->node_base.key == 2);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 2);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 1);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 3);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->node_base.key == 2);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 2);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 1);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 3);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->node_base.key == 2);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 10);
    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 20);

    assert(subtree not_eq NULL);
    assert(subtree->node_base.key == 2);
    assert(subtree->balance == 0);
    assert(((__avl_tree_node *)(subtree->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.left)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(subtree->node_base.left))->node_base.key == 1);
    assert(((__avl_tree_node *)(subtree->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.left))->node_base.parent)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(subtree->node_base.right))->node_base.key == 3);
    assert(((__avl_tree_node *)(subtree->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.right))->node_base.parent)) == subtree);

    assert(tree.__root->node_base.key == 10);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 10);
    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 20);

    assert(subtree not_eq NULL);
    assert(subtree->node_base.key == 2);
    assert(subtree->balance == 0);
    assert(((__avl_tree_node *)(subtree->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.left)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(subtree->node_base.left))->node_base.key == 1);
    assert(((__avl_tree_node *)(subtree->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.left))->node_base.parent)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(subtree->node_base.right))->node_base.key == 3);
    assert(((__avl_tree_node *)(subtree->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.right))->node_base.parent)) == subtree);

    assert(tree.__root->node_base.key == 10);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 20);
    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 10);

    assert(subtree not_eq NULL);
    assert(subtree->node_base.key == 40);
    assert(subtree->balance == 0);
    assert(((__avl_tree_node *)(subtree->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.right)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(subtree->node_base.left))->node_base.key == 30);
    assert(((__avl_tree_node *)(subtree->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.left))->node_base.parent)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(subtree->node_base.right))->node_base.key == 50);
    assert(((__avl_tree_node *)(subtree->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.right))->node_base.parent)) == subtree);

    assert(tree.__root->node_base.key == 20);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 20);
    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 10);

    assert(subtree not_eq NULL);
    assert(subtree->node_base.key == 40);
    assert(subtree->balance == 0);
    assert(((__avl_tree_node *)(subtree->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.right)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(subtree->node_base.left))->node_base.key == 30);
    assert(((__avl_tree_node *)(subtree->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.left))->node_base.parent)) == subtree);

    assert(((__avl_tree_node *)(subtree->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(subtree->node_base.right))->node_base.key == 50);
    assert(((__avl_tree_node *)(subtree->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(subtree->node_base.right))->node_base.parent)) == subtree);

    assert(tree.__root->node_base.key == 20);

    avl_tree_destroy(&tree);
}

static void
test_avl_tree_insert_existing_element(void)
{
    avl_tree tree = {0};

    __avl_tree_node *first = avl_tree_insert(&tree, 10, 100);
    assert(first not_eq NULL);
    assert(first->node_base.key == 10);
    assert(first->node_base.value == 100);

    __avl_tree_node *second = avl_tree_insert(&tree, 20, 200);
    assert(second not_eq NULL);
    assert(second->node_base.key == 20);
    assert(second->node_base.value == 200);

    __avl_tree_node *third = avl_tree_insert(&tree, 30, 300);
    assert(third not_eq NULL);
    assert(third->node_base.key == 30);
    assert(third->node_base.value == 300);

    __avl_tree_node *existing = avl_tree_insert(&tree, 20, 999);
    assert(existing == second);
    assert(avl_tree_find(&tree, 20) == second);
    assert(avl_tree_find(&tree, 25) == NULL);
    assert(existing->node_base.key == 20);
    assert(existing->node_base.value == 200); 

    assert(tree.__size == 3);
    assert(tree.__root->node_base.key == 20);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 12);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 11);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 1);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 14);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.key == 13);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 15);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(tree.__root->node_base.key == 12);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 20);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 10);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 30);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->node_base.key == 20);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 13);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 11);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 14);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == -1);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.key == 12);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 15);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(tree.__root->node_base.key == 13);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 17);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 16);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 1);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 19);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 15);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.key == 18);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(tree.__root->node_base.key == 17);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 10);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 0);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 20);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(tree.__root->node_base.key == 10);

    avl_tree_destroy(&tree);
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

    assert(root not_eq NULL);
    assert(root->node_base.key == 18);
    assert(root->balance == 0);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);

    assert(((__avl_tree_node *)(root->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 16);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(root->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 19);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == -1);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 15);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.key == 17);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)) not_eq NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));

    assert(tree.__root->node_base.key == 18);

    avl_tree_destroy(&tree);
}

static void
test_avl_tree_erase_root(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);

    avl_tree_erase(&tree, 10);

    assert(tree.__root == NULL);

    avl_tree_destroy(&tree);
}

static void
test_avl_tree_erase_leaf(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);

    avl_tree_erase(&tree, 5);

    assert(tree.__root->node_base.key == 10);
    assert(tree.__root->balance == -1);

    assert(((__avl_tree_node *)(tree.__root->node_base.left)) == NULL);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == 0);

    avl_tree_destroy(&tree);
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

    assert(tree.__root->node_base.key == 10);
    assert(tree.__root->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.left))->node_base.key == 3);
    assert(((__avl_tree_node *)(tree.__root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == 0);

    avl_tree_destroy(&tree);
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

    assert(tree.__root->node_base.key == 10);
    assert(tree.__root->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.left))->node_base.key == 7);
    assert(((__avl_tree_node *)(tree.__root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == 0);

    avl_tree_destroy(&tree);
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

    assert(tree.__root->node_base.key == 12);
    assert(tree.__root->balance == -1);

    assert(((__avl_tree_node *)(tree.__root->node_base.left))->node_base.key == 5);
    assert(((__avl_tree_node *)(tree.__root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == -1);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.right))->node_base.key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.right))->balance == 0);

    avl_tree_destroy(&tree);
}

static void
test_avl_tree_erase_nonexistent_key(void)
{
    avl_tree tree = {0};

    avl_tree_insert(&tree, 10, 100);
    avl_tree_insert(&tree, 5, 50);
    avl_tree_insert(&tree, 15, 150);

    avl_tree_erase(&tree, 20);

    assert(tree.__root->node_base.key == 10);
    assert(tree.__root->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.left))->node_base.key == 5);
    assert(((__avl_tree_node *)(tree.__root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(tree.__root->node_base.right))->node_base.key == 15);
    assert(((__avl_tree_node *)(tree.__root->node_base.right))->balance == 0);

    avl_tree_destroy(&tree);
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

    assert(root->node_base.key == 35);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 20);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.key == 30);

    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 50);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.key == 40);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 80);

    avl_tree_destroy(&tree);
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

    assert(root->node_base.key == 65);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 50);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.key == 60);

    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 80);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.key == 70);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 90);

    avl_tree_destroy(&tree);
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

    assert(root->node_base.key == 100);
    assert(root->balance == -1);

    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 35);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->node_base.key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.key == 30);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.key == 50);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->node_base.key == 40);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->node_base.key == 80);

    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 150);

    avl_tree_destroy(&tree);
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

    assert(root->node_base.key == 100);
    assert(root->balance == 1);

    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 50);

    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 165);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.key == 150);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->node_base.key == 120);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->node_base.key == 160);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 180);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.key == 170);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->node_base.key == 190);

    avl_tree_destroy(&tree);
}

static int
__avl_tree_test_check_properties
(
    __avl_tree_node *node,
    __avl_tree_node *parent,
    int64_t min_key,
    int64_t max_key,
    size_t *count
)
{
    if (node == NULL)
    {
        return 0;
    }

    assert(((__avl_tree_node *)(node->node_base.parent)) == parent);
    assert(node->node_base.key > min_key);
    assert(node->node_base.key < max_key);

    int left_height = __avl_tree_test_check_properties
    (
        ((__avl_tree_node *)(node->node_base.left)),
        node,
        min_key,
        node->node_base.key,
        count
    );

    int right_height = __avl_tree_test_check_properties
    (
        ((__avl_tree_node *)(node->node_base.right)),
        node,
        node->node_base.key,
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
assert_avl_tree_properties(const avl_tree *tree, size_t expected_size)
{
    size_t count = 0;
    __avl_tree_test_check_properties(tree->__root, NULL, INT64_MIN, INT64_MAX, &count);
    assert(count == expected_size);
    assert(tree->__size == count);
}

static void
check_avl_sequence(const tree_step *steps)
{
    avl_tree tree = avl_tree_create();
    for (int i = 0; i < SEQUENCE_LENGTH; ++i) {
        const tree_step *step = &steps[i];
        if (step->insert) {
            __avl_tree_node *node = avl_tree_insert(&tree, step->key, step->value);
            assert(node and node == avl_tree_find(&tree, step->key));
        }
        else {
            avl_tree_erase(&tree, step->key);
        }

        assert_avl_tree_properties(&tree, step->size);
        for (int j = 0; j < SEQUENCE_KEY_COUNT; ++j) {
            const __avl_tree_node *node = avl_tree_find(&tree, sequence_keys[j]);
            assert((node not_eq NULL) == step->present[j]);
            if (node) {
                assert(node->node_base.key == sequence_keys[j]);
                assert(node->node_base.value == sequence_values[j]);
            }
        }
    }
    avl_tree_destroy(&tree);
}

static void
test_avl_tree_erase_root_with_one_child(void)
{
    avl_tree tree = avl_tree_create();
    for (int sign = 1; sign >= -1; sign -= 2) {
        avl_tree_erase(&tree, 0);
        assert_avl_tree_properties(&tree, 0);
        avl_tree_insert(&tree, 0, 42);
        avl_tree_insert(&tree, sign, 0);

        avl_tree_erase(&tree, 0);
        assert_avl_tree_properties(&tree, 1);
        assert(avl_tree_find(&tree, 0) == NULL);
        assert(tree.__root->node_base.key == sign);
        assert(tree.__root->node_base.value == 0);

        avl_tree_erase(&tree, sign);
        assert_avl_tree_properties(&tree, 0);
    }
    avl_tree_destroy(&tree);
}

static void
test_avl_tree_erase_cascade(int sign)
{
    // При sign = 1 удаление 1 вызывает левый поворот у 2, а затем у корня 5.
    // При sign = -1 оба поворота правые.
    const int keys[] = {5, 2, 8, 1, 3, 6, 10, 4, 7, 9, 11, 12};
    const size_t count = sizeof(keys) / sizeof(keys[0]);
    avl_tree tree = avl_tree_create();
    for (size_t i = 0; i < count; ++i) {
        avl_tree_insert(&tree, sign * keys[i], keys[i] * 10);
    }
    assert_avl_tree_properties(&tree, count);
    assert(tree.__root->node_base.key == sign * 5);

    avl_tree_erase(&tree, sign);

    assert_avl_tree_properties(&tree, count - 1);
    assert(tree.__root->node_base.key == sign * 8);
    assert(avl_tree_find(&tree, sign) == NULL);
    for (int key = 2; key <= 12; ++key) {
        const __avl_tree_node *node = avl_tree_find(&tree, sign * key);
        assert(node and node->node_base.value == key * 10);
    }
    avl_tree_destroy(&tree);
}

static void
test_avl_tree_mixed_operations(void)
{
    enum { KEY_COUNT = 128, OPERATIONS = 10000 };
    avl_tree tree = avl_tree_create();
    // Ноль означает, что ключ отсутствует. Дубликат сохраняет номер первой вставки.
    int values[KEY_COUNT] = {0};
    size_t size = 0;

    srand(12345);
    for (int step = 1; step <= OPERATIONS; ++step) {
        int key = rand() % KEY_COUNT;
        if (rand() < RAND_MAX / 2) {
            __avl_tree_node *node = avl_tree_insert(&tree, key, step);
            if (values[key] == 0) {
                values[key] = step;
                ++size;
            }
            assert(node == avl_tree_find(&tree, key));
        }
        else {
            avl_tree_erase(&tree, key);
            if (values[key] not_eq 0) {
                values[key] = 0;
                --size;
            }
        }

        assert_avl_tree_properties(&tree, size);
        for (int i = 0; i < KEY_COUNT; ++i) {
            const __avl_tree_node *node = avl_tree_find(&tree, i);
            assert((node == NULL) == (values[i] == 0));
            if (node) {
                assert(node->node_base.key == i and node->node_base.value == values[i]);
            }
        }
    }
    avl_tree_destroy(&tree);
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

    avl_tree_destroy(&tree);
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

    avl_tree_destroy(&tree);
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

    avl_tree_destroy(&tree);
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

    assert(root->node_base.key == 80);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 50);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 100);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);

    /* Left subtree of 50. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->node_base.key == 10);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.key == 35);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)));

    /* Right subtree of 50. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.key == 70);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->node_base.key == 65);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->node_base.key == 75);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)));

    /* Left subtree of 100. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.key == 90);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->node_base.key == 85);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->node_base.key == 95);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)));

    /* Right subtree of 100. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 150);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.key == 130);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->node_base.key == 180);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.left)) == NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.right)) == NULL);

    avl_tree_destroy(&tree);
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

    assert(root->node_base.key == 120);
    assert(((__avl_tree_node *)(root->node_base.parent)) == NULL);
    assert(root->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.left))->node_base.key == 100);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(root->node_base.right))->node_base.key == 150);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.parent)) == root);
    assert(((__avl_tree_node *)(root->node_base.right))->balance == 0);

    /* Left subtree of 100. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.key == 50);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->node_base.key == 20);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.key == 70);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left)));

    /* Right subtree of 100. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.key == 110);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.left)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->node_base.key == 105);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->node_base.key == 115);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.right)));

    /* Left subtree of 150. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.key == 130);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->node_base.key == 125);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->node_base.key == 135);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.left)));

    /* Right subtree of 150. */

    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.key == 180);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(root->node_base.right)));
    assert(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->balance == 0);

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.key == 165);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.left))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->node_base.key == 190);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right))->node_base.right))->node_base.parent)) == ((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.right))->node_base.right)));

    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.left)) == NULL);
    assert(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(((__avl_tree_node *)(root->node_base.left))->node_base.left))->node_base.right))->node_base.right)) == NULL);

    avl_tree_destroy(&tree);
}

static int
linear_find(const int *keys, int count, int key)
{
    for (int i = 0; i < count; ++i) {
        if (keys[i] == key) {
            return i;
        }
    }
    return -1;
}

static void
test_avl_tree_find_vs_unsorted_array(void)
{
    enum { COUNT = 20000 };
    int keys[COUNT];
    for (int i = 0; i < COUNT; ++i) {
        keys[i] = i;
    }

    srand(42);
    for (int i = COUNT - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);
        int tmp = keys[i];
        keys[i] = keys[j];
        keys[j] = tmp;
    }

    avl_tree tree = avl_tree_create();
    for (int i = 0; i < COUNT; ++i) {
        avl_tree_insert(&tree, keys[i], i);
    }

    int array_hits = 0;
    clock_t start = clock();
    for (int key = 0; key < COUNT; ++key)
    {
        int index = linear_find(keys, COUNT, key);
        array_hits += index >= 0 and keys[index] == key;
    }
    clock_t end = clock();
    assert(start not_eq (clock_t)-1 and end > start);
    assert(array_hits == COUNT);
    double array_ms = (double)(end - start) * 1000 / CLOCKS_PER_SEC;

    int tree_hits = 0;
    start = clock();
    for (int key = 0; key < COUNT; ++key)
    {
        __avl_tree_node *node = avl_tree_find(&tree, key);
        tree_hits += node not_eq NULL and node->node_base.key == key;
    }
    end = clock();
    assert(start not_eq (clock_t)-1 and end > start);
    assert(tree_hits == COUNT);
    double tree_ms = (double)(end - start) * 1000 / CLOCKS_PER_SEC;

    assert(tree_ms * 10 <= array_ms);

    for (int i = 0; i < COUNT; ++i) {
        avl_tree_erase(&tree, keys[i]);
    }

    avl_tree_destroy(&tree);
}

int
main(void)
{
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
    test_avl_tree_erase_root();
    test_avl_tree_erase_leaf();
    test_avl_tree_erase_node_with_left_child();
    test_avl_tree_erase_node_with_right_child();
    test_avl_tree_erase_root_with_one_child();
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
    test_avl_tree_erase_cascade(1);
    test_avl_tree_erase_cascade(-1);
    test_tree_sequences(check_avl_sequence);
    test_avl_tree_mixed_operations();

    test_avl_tree_find_vs_unsorted_array();

    puts("All tests are passed");
    return EXIT_SUCCESS;
}
