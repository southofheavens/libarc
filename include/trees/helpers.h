#ifndef __INCLUDE_TREES_HELPERS_H__
#define __INCLUDE_TREES_HELPERS_H__

typedef struct __tree_node_base __tree_node_base;
struct __tree_node_base
{
    __tree_node_base *parent;
    __tree_node_base *left;
    __tree_node_base *right;

    int key;
    int value;
};

// Возвращает найденный узел, родителя для вставки или NULL для пустого дерева.
__tree_node_base *
__tree_find_or_parent
(
    __tree_node_base *root,
    int key
);

__tree_node_base *
__tree_left_rotate
(
    __tree_node_base *rotatable_node
);

__tree_node_base *
__tree_right_rotate
(
    __tree_node_base *rotatable_node
);

__tree_node_base *
__tree_find_max_in_left_subtree
(
    __tree_node_base *node
);

__tree_node_base *
__tree_find_min_in_right_subtree
(
    __tree_node_base *node
);

void
__tree_destroy_helper
(
    __tree_node_base *node
);

#endif // __INCLUDE_TREES_HELPERS_H__
