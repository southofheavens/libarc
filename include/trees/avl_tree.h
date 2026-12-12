#ifndef __INCLUDE_TREES_AVL_TREE_H__
#define __INCLUDE_TREES_AVL_TREE_H__

#include <stdint.h>
#include <stdlib.h>

#include <trees/helpers.h>

typedef struct __avl_tree_node __avl_tree_node;
struct __avl_tree_node
{
    __tree_node_base node_base;

    int key;
    int value;
    int8_t balance : 2;
};

typedef struct avl_tree
{
    __avl_tree_node *__root;
    size_t __size;
} avl_tree;

avl_tree 
avl_tree_create(void);

__avl_tree_node *
__avl_tree_find
(
    avl_tree *tree,
    int key
);

__avl_tree_node *
avl_tree_find
(
    avl_tree *tree,
    int key
);

__avl_tree_node *
avl_tree_insert
(
    avl_tree *tree,
    int key,
    int value
);

void
avl_tree_erase
(
    avl_tree *tree,
    int key
);

#endif // __INCLUDE_TREES_AVL_TREE_H__
