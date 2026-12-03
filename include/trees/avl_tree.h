#ifndef __AVL_TREE_H__
#define __AVL_TREE_H__

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct __avl_tree_node __avl_tree_node;
struct __avl_tree_node
{
    __avl_tree_node *parent;
    __avl_tree_node *left;
    __avl_tree_node *right;
    int key;
    int value;
    int8_t balance : 2;
};

typedef struct __avl_tree_sentinel
{
    __avl_tree_node *root;
    __avl_tree_node *left;
    __avl_tree_node *right;
} __avl_tree_sentinel;

typedef struct avl_tree 
{
    __avl_tree_sentinel __sentinel;
    size_t __size;
} avl_tree;

typedef struct avl_tree_iterator
{
    avl_tree *__tree;
    __avl_tree_node *__node;
} avl_tree_iterator;

bool
avl_tree_iterator_equal
(
    avl_tree_iterator lhs,
    avl_tree_iterator rhs
);

__avl_tree_node *
__left_rotate
(
    __avl_tree_node *rotatable_node
);

__avl_tree_node *
__right_rotate
(
    __avl_tree_node *rotatable_node
);

avl_tree 
avl_tree_create(void);

avl_tree_iterator
avl_tree_begin
(
    avl_tree *tree
);

avl_tree_iterator
avl_tree_last
(
    avl_tree *tree
);

avl_tree_iterator
avl_tree_end
(
    avl_tree *tree
);

__avl_tree_node *
__avl_tree_find
(
    avl_tree *tree,
    int key
);

avl_tree_iterator
avl_tree_find
(
    avl_tree *tree,
    int key
);

avl_tree_iterator
avl_tree_insert
(
    avl_tree *tree,
    int key,
    int value
);

__avl_tree_node *
__avl_tree_find_max_in_left_subtree
(
    __avl_tree_node *node
);

__avl_tree_node *
__avl_tree_find_min_in_right_subtree
(
    __avl_tree_node *node
);

void
avl_tree_erase
(
    avl_tree *tree,
    int key
);

void
__avl_tree_printf
(
    avl_tree *tree
);

#endif // __AVL_TREE_H__
