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

    int key;
    int value;
    __rb_tree_node_color color : 1;
};

typedef struct __rb_tree_sentinel
{
    __rb_tree_node *root;
    __rb_tree_node *left;
    __rb_tree_node *right;
} __rb_tree_sentinel;

typedef struct rb_tree
{
    __rb_tree_sentinel __sentinel;
    size_t __size;
} rb_tree;

#endif // __INCLUDE_TREES_RB_TREE_H__
