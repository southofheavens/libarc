#include <trees/helpers.h>

#include <iso646.h>
#include <stdio.h>
#include <stdlib.h>

__tree_node_base *
__tree_find_or_parent
(
    __tree_node_base *root,
    int key
)
{
    __tree_node_base *node = root;
    __tree_node_base *parent = NULL;
    while (node)
    {
        if (node->key == key) {
            return node;
        }
        parent = node;
        node = key < node->key ? node->left : node->right;
    }
    return parent;
}

__tree_node_base *
__tree_left_rotate
(
    __tree_node_base *rotatable_node
)
{
    if (rotatable_node == NULL or rotatable_node->right == NULL) 
    {
        fprintf(stderr, "__tree_left_rotate");
        exit(EXIT_FAILURE);
    }

    __tree_node_base *parent_of_current_subtree = rotatable_node->parent;
    __tree_node_base *resuspensible_tree_root = rotatable_node->right->left;
    __tree_node_base *new_current_subtree_root = rotatable_node->right;

    if (parent_of_current_subtree)
    {
        if (parent_of_current_subtree->left == rotatable_node) {
            parent_of_current_subtree->left = new_current_subtree_root;
        }
        else {
            parent_of_current_subtree->right = new_current_subtree_root;
        }
    }
    new_current_subtree_root->parent = parent_of_current_subtree;

    new_current_subtree_root->left = rotatable_node;
    rotatable_node->parent = new_current_subtree_root;

    if (resuspensible_tree_root) {
        resuspensible_tree_root->parent = rotatable_node;
    }
    rotatable_node->right = resuspensible_tree_root;

    return new_current_subtree_root;
}
 
__tree_node_base *
__tree_right_rotate
(
    __tree_node_base *rotatable_node
)
{
    if (rotatable_node == NULL or rotatable_node->left == NULL) 
    { 
        fprintf(stderr, "__tree_right_rotate");
        exit(EXIT_FAILURE);
    }

    __tree_node_base *parent_of_current_subtree = rotatable_node->parent;
    __tree_node_base *resuspensible_tree_root = rotatable_node->left->right;
    __tree_node_base *new_current_subtree_root = rotatable_node->left;

    if (parent_of_current_subtree)
    {
        if (parent_of_current_subtree->left == rotatable_node) {
            parent_of_current_subtree->left = new_current_subtree_root;
        }
        else {
            parent_of_current_subtree->right = new_current_subtree_root;
        }
    }
    new_current_subtree_root->parent = parent_of_current_subtree;

    new_current_subtree_root->right = rotatable_node;
    rotatable_node->parent = new_current_subtree_root;

    if (resuspensible_tree_root) {
        resuspensible_tree_root->parent = rotatable_node;
    }
    rotatable_node->left = resuspensible_tree_root;

    return new_current_subtree_root;
}

__tree_node_base *
__tree_find_max_in_left_subtree
(
    __tree_node_base *node
)
{
    if (node == NULL)
    {
        fprintf(stderr, "__tree_find_max_in_left_subtree");
        exit(EXIT_FAILURE);
    }

    if (node->left == NULL) {
        return NULL;
    }
    __tree_node_base *left_son = node->left;
    while (left_son->right) {
        left_son = left_son->right;
    }
    return left_son;
}

__tree_node_base *
__tree_find_min_in_right_subtree
(
    __tree_node_base *node
)
{
    if (node == NULL)
    {
        fprintf(stderr, "__tree_find_min_in_right_subtree");
        exit(EXIT_FAILURE);
    }  

    if (node->right == NULL) {
        return NULL;
    }
    __tree_node_base *right_son = node->right;
    while (right_son->left) {
        right_son = right_son->left;
    }
    return right_son;
}

void
__tree_destroy_helper
(
    __tree_node_base *node
)
{
    if (node->left) {
        __tree_destroy_helper(node->left);
    }
    if (node->right) {
        __tree_destroy_helper(node->right);
    }
    free(node);
}
