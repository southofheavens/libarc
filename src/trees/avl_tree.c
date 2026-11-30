#include <trees/avl_tree.h>

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
 
__avl_tree_node *
__left_rotate
(
    __avl_tree_node *rotatable_node
)
{
    if (rotatable_node == NULL || rotatable_node->right == NULL) 
    {
        fprintf(stderr, "__left_rotate");
        exit(EXIT_FAILURE);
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
    if (rotatable_node == NULL || rotatable_node->left == NULL) 
    { 
        fprintf(stderr, "__right_rotate");
        exit(EXIT_FAILURE);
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

/*
bool 
__is_left_son
(
    __avl_tree_node *node
)
{
    if (node == NULL || node->parent == NULL)
    {
        fprintf(stderr, "__is_left_son");
        exit(EXIT_FAILURE); 
    }

    
}

bool
__is_right_son
(
    __avl_tree_node *node
)
{
    if (node == NULL || node->parent == NULL)
    {
        fprintf(stderr, "__is_left_son");
        exit(EXIT_FAILURE); 
    }
}
*/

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
    avl_tree *tree
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_begin");
        exit(EXIT_FAILURE);
    }

    avl_tree_iterator it;

    it.__tree = tree;
    if (tree->__sentinel.left == NULL) {
        it.__node = (__avl_tree_node *)(&(tree->__sentinel));
    }
    else {
        it.__node = tree->__sentinel.left;
    }

    return it;
}

avl_tree_iterator
avl_tree_last
(
    avl_tree *tree
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_last");
        exit(EXIT_FAILURE);
    }

    avl_tree_iterator it;
    
    it.__tree = tree;
    if (tree->__sentinel.right == NULL) {
        it.__node = (__avl_tree_node *)(&(tree->__sentinel));
    }
    else {
        it.__node = tree->__sentinel.right;
    }

    return it;
}

avl_tree_iterator
avl_tree_end
(
    avl_tree *tree
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_end");
        exit(EXIT_FAILURE);
    }

    avl_tree_iterator it = 
    {
        .__tree = tree,
        .__node = (__avl_tree_node *)(&(tree->__sentinel))
    };

    return it;
}

__avl_tree_node *
__avl_tree_find
(
    avl_tree *tree,
    int key
)
{
    if (tree == NULL) 
    {
        fprintf(stderr, "__avl_tree_find");
        exit(EXIT_FAILURE);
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
    int key
)
{
    if (tree == NULL) 
    {
        fprintf(stderr, "avl_tree_find");
        exit(EXIT_FAILURE);
    }

    avl_tree_iterator it;
    it.__tree = tree;

    __avl_tree_node *find_result = __avl_tree_find(tree, key);
    if (find_result == NULL || find_result->key != key)
    {
        it.__node = (__avl_tree_node *)(&(tree->__sentinel));
        return it;
    }
    it.__node = find_result;
    return it;
}

avl_tree_iterator
avl_tree_insert_case_empty_tree
(
    avl_tree *tree,
    int key,
    int value
)
{
    if (tree == NULL) 
    {
        fprintf(stderr, "avl_tree_insert_case_empty_tree");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *new_node = (__avl_tree_node *)malloc(sizeof(__avl_tree_node));
    if (new_node == NULL)
    {
        fprintf(stderr, "malloc fail");
        exit(EXIT_FAILURE);
    }

    new_node->balance = 0;
    new_node->key = key;
    new_node->value = value;
    new_node->parent = NULL;
    new_node->left = NULL;
    new_node->right = NULL;

    tree->__sentinel.left = new_node;
    tree->__sentinel.root = new_node;
    tree->__sentinel.right = new_node;
    tree->__size = 1;

    avl_tree_iterator it;
    it.__tree = tree;
    it.__node = new_node;

    return it;
}

void
avl_tree_restore_sentinel_properties
(
    avl_tree *tree,
    __avl_tree_node *inserted_node
)
{
    if (tree == NULL || inserted_node == NULL) 
    {
        fprintf(stderr, "avl_tree_restore_sentinel_properties");
        exit(EXIT_FAILURE);
    }

    if (inserted_node->key < tree->__sentinel.left->key) {
        tree->__sentinel.left = inserted_node;
    }
    else if (inserted_node->key > tree->__sentinel.right->key) {
        tree->__sentinel.right = inserted_node;
    }
}

__avl_tree_node *
avl_tree_restore_tree_properties_after_insert_up_on_the_left
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL || node == NULL)
    {
        fprintf(stderr, "avl_tree_restore_tree_properties_after_insert_up_on_the_left");
        exit(EXIT_FAILURE);
    }

    if (node->parent->balance == 1) // после инкремента баланс станет равен двум
    {
        if (node->balance == 1)
        {
            __avl_tree_node *new_subtree_root = __right_rotate(node->parent);
            if (new_subtree_root->right == tree->__sentinel.root) {
                tree->__sentinel.root = new_subtree_root;
            }

            new_subtree_root->balance = 0;
            new_subtree_root->right->balance = 0;
            
            return new_subtree_root;
        }
        else // node->balance == -1 
        {
            int8_t balance_of_right_son_node = node->right->balance;

            __avl_tree_node *new_subtree_root = __right_rotate(__left_rotate(node)->parent);
            if (new_subtree_root->right == tree->__sentinel.root) {
                tree->__sentinel.root = new_subtree_root;
            }

            switch (balance_of_right_son_node)
            {
                case -1:
                    new_subtree_root->left->balance = 1;
                    new_subtree_root->right->balance = 0;
                    break;
                case 0:
                    new_subtree_root->left->balance = 0;
                    new_subtree_root->right->balance = 0;
                    break;
                case 1:
                    new_subtree_root->left->balance = 0;
                    new_subtree_root->right->balance = -1;
                    break;
                default:
                    break;
            }
            new_subtree_root->balance = 0;

            return new_subtree_root;
        }
    }
    else 
    {
        (node->parent->balance)++;
        return node->parent;
    }
}

__avl_tree_node *
avl_tree_restore_tree_properties_after_insert_up_on_the_right
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL || node == NULL)
    {
        fprintf(stderr, "avl_tree_restore_tree_properties_after_insert_up_on_the_right");
        exit(EXIT_FAILURE);
    }

    if (node->parent->balance == -1) // после декремента баланс станет равен минус двум
    {
        if (node->balance == -1)
        {
            __avl_tree_node *new_subtree_root = __left_rotate(node->parent);
            if (new_subtree_root->left == tree->__sentinel.root) {
                tree->__sentinel.root = new_subtree_root;
            }

            new_subtree_root->balance = 0;
            new_subtree_root->left->balance = 0;
            
            return new_subtree_root;
        }
        else // node->balance == 1 
        {
            int8_t balance_of_left_son_node = node->left->balance;

            __avl_tree_node *new_subtree_root = __left_rotate(__right_rotate(node)->parent);
            if (new_subtree_root->left == tree->__sentinel.root) {
                tree->__sentinel.root = new_subtree_root;
            }

            switch (balance_of_left_son_node)
            {
                case -1:
                    new_subtree_root->left->balance = 1;
                    new_subtree_root->right->balance = 0;
                    break;
                case 0:
                    new_subtree_root->left->balance = 0;
                    new_subtree_root->right->balance = 0;
                    break;
                case 1:
                    new_subtree_root->left->balance = 0;
                    new_subtree_root->right->balance = -1;
                    break;
                default:
                    break;
            }
            new_subtree_root->balance = 0;

            return new_subtree_root;
        }
    }
    else 
    {
        (node->parent->balance)--;
        return node->parent;
    }
}

void
avl_tree_restore_tree_properties_after_insert
(
    avl_tree *tree,
    __avl_tree_node *inserted_node
)
{
    if (tree == NULL || inserted_node == NULL)
    {
        fprintf(stderr, "avl_tree_restore_tree_properties_after_insert");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *node = inserted_node;
    do
    {
        if (node->parent->left == node) {
            node = avl_tree_restore_tree_properties_after_insert_up_on_the_left(tree, node);
        }
        else {
            node = avl_tree_restore_tree_properties_after_insert_up_on_the_right(tree, node);
        }
    }
    while (node->balance != 0 && node->parent);
}

avl_tree_iterator
avl_tree_insert_case_non_empty_tree
(
    avl_tree *tree,
    int key,
    int value,
    __avl_tree_node *insert_node_parent /* родитель нового вставляемого узла */
)
{
    if (tree == NULL || insert_node_parent == NULL) 
    {
        fprintf(stderr, "avl_tree_insert_case_non_empty_tree");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *new_node = (__avl_tree_node *)malloc(sizeof(__avl_tree_node));
    if (new_node == NULL)
    {
        fprintf(stderr, "malloc fail");
        exit(EXIT_FAILURE);
    }

    new_node->balance = 0;
    new_node->key = key;
    new_node->value = value;
    new_node->parent = insert_node_parent;
    new_node->left = NULL;
    new_node->right = NULL;

    if (key < insert_node_parent->key) {
        insert_node_parent->left = new_node;
    }
    else {
        insert_node_parent->right = new_node;
    }

    avl_tree_restore_tree_properties_after_insert(tree, new_node);
    avl_tree_restore_sentinel_properties(tree, new_node);

    (tree->__size)++;

    avl_tree_iterator it;
    it.__tree = tree;
    it.__node = new_node;

    return it;
}

avl_tree_iterator
avl_tree_insert
(
    avl_tree *tree,
    int key,
    int value
)
{
    if (tree == NULL) 
    {
        fprintf(stderr, "avl_tree_insert");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node * find_result = __avl_tree_find(tree, key);
    if (find_result == NULL) {
        return avl_tree_insert_case_empty_tree(tree, key, value);
    }
    else if (find_result->key == key)
    {
        avl_tree_iterator it =
        {
            .__tree = tree,
            .__node = find_result
        };
        return it;
    }
    else {
        return avl_tree_insert_case_non_empty_tree(tree, key, value, find_result);
    }
}

static void
__avl_tree_printf_helper
(
    __avl_tree_node *node,
    size_t level
)
{
    if (node == NULL) {
        return;
    }

    __avl_tree_printf_helper(node->right, level + 1);

    printf("%*s%d (%d) [%d]\n",
           (int)(level * 4), "",
           node->key,
           node->value,
           node->balance);

    __avl_tree_printf_helper(node->left, level + 1);
}

void
__avl_tree_printf
(
    avl_tree *tree
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "__avl_tree_printf");
        exit(EXIT_FAILURE);
    }

    if (tree->__sentinel.root == NULL) {
        printf("\n");
    }
    else {
        __avl_tree_printf_helper(tree->__sentinel.root, 0);
    }
}
