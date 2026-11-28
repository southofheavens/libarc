#include <trees/avl_tree.h>

#include <stdlib.h>
#include <string.h>
 
__avl_tree_node *
__left_rotate
(
    __avl_tree_node *rotatable_node
)
{
    if (rotatable_node == NULL || rotatable_node->right == NULL) {
        return NULL;
    }

    __avl_tree_node *parent_of_current_subtree = rotatable_node->parent;
    __avl_tree_node *resuspensible_tree_root = rotatable_node->right->left;
    __avl_tree_node *new_current_subtree_root = rotatable_node->right;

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
 
__avl_tree_node *
__right_rotate
(
    __avl_tree_node *rotatable_node
)
{
    if (rotatable_node == NULL || rotatable_node->left == NULL) { 
        return NULL;
    }

    __avl_tree_node *parent_of_current_subtree = rotatable_node->parent;
    __avl_tree_node *resuspensible_tree_root = rotatable_node->left->right;
    __avl_tree_node *new_current_subtree_root = rotatable_node->left;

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

bool
avl_tree_iterator_equal
(
    avl_tree_iterator lhs,
    avl_tree_iterator rhs
)
{
    if (lhs.__tree == rhs.__tree && lhs.__node == rhs.__node) {
        return true;
    }
    return false;
}

avl_tree
avl_tree_create(void)
{
    avl_tree tree;
    tree.__sentinel.root = NULL;
    tree.__sentinel.left = NULL;
    tree.__sentinel.right = NULL;
    tree.__size = 0;

    return tree;
}

avl_tree_iterator
avl_tree_begin
(
    avl_tree *tree,
    avl_tree_get_iterator_result *result
)
{

}

avl_tree_iterator
avl_tree_last
(
    avl_tree *tree,
    avl_tree_get_iterator_result *result
)
{

}

avl_tree_iterator
avl_tree_end
(
    avl_tree *tree,
    avl_tree_get_iterator_result *result
)
{
    
}

__avl_tree_node *
__avl_tree_find
(
    avl_tree *tree,
    int key
)
{
    if (tree == NULL) {
        return NULL;
    }

    __avl_tree_node *node = tree->__sentinel.root;
    while (node)
    {
        if (node->key == key || (key > node->key && node->right == NULL) || (key < node->key && node->left == NULL)) {
            return node;
        }
        
        if (key > node->key) {
            node = node->right;
        }
        else {
            node = node->left;
        }
    }
    return NULL;
}

avl_tree_iterator
avl_tree_find
(
    avl_tree *tree,
    int key,
    avl_tree_find_result *result
)
{
    avl_tree_iterator it;

    if (tree == NULL)
    {
        memset(&it, 0, sizeof(avl_tree_iterator));

        if (result != NULL) {
            *result = AVL_TREE_FIND_RESULT_FAIL;
        }

        return it;
    }

    it.__tree = tree;
    *result = AVL_TREE_FIND_RESULT_SUCCESS;

    __avl_tree_node *find_result = __avl_tree_find(tree, key);
    if (find_result == NULL || find_result->key != key)
    {
        it.__node = &(tree->__sentinel);
        return it;
    }
    it.__node = find_result;
    return it;
}

avl_tree_iterator
avl_tree_insert
(
    avl_tree *tree,
    int key,
    int value,
    avl_tree_insert_result *result
)
{
    if (tree == NULL)
    {
        avl_tree_iterator it;
        memset(&it, 0, sizeof(avl_tree_iterator));
        
        if (result != NULL) {
            *result = AVL_TREE_INSERT_RESULT_FAIL;
        }

        return it;
    }


}