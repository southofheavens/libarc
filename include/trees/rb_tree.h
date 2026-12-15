#ifndef __INCLUDE_TREES_RB_TREE_H__
#define __INCLUDE_TREES_RB_TREE_H__

#include <stdlib.h>

#include <trees/helpers.h>

typedef enum __rb_tree_node_color
{
    RB_TREE_NODE_COLOR_RED,
    RB_TREE_NODE_COLOR_BLACK
} __rb_tree_node_color;

typedef struct __rb_tree_node __rb_tree_node;
struct __rb_tree_node
{
    __tree_node_base node_base;

    __rb_tree_node_color color : 1;
};

typedef struct rb_tree
{
    __rb_tree_node *__root;
    size_t __size;
} rb_tree;

rb_tree
rb_tree_create(void);

void
rb_tree_destroy
(
    rb_tree *tree
);

__rb_tree_node *
rb_tree_insert
(
    rb_tree *tree,
    int key,
    int value
);

void
rb_tree_erase
(
    rb_tree *tree,
    int key
);

#endif // __INCLUDE_TREES_RB_TREE_H__
