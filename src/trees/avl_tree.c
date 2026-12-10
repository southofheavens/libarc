#include <trees/avl_tree.h>

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef enum avl_tree_ascending_child_side : uint8_t
{
    AVL_TREE_ASCENDING_CHILD_SIDE_LEFT,
    AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT
} avl_tree_ascending_child_side;

typedef struct avl_tree_ascending_path
{
    __avl_tree_node *parent;
    avl_tree_ascending_child_side child_side;
} avl_tree_ascending_path;
 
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

avl_tree_ascending_path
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

    tree->__sentinel.root = new_node;

    return (avl_tree_ascending_path)
    {
        .parent = NULL,
        /**
         * В данном случае не имеет значения, с какой стороны был удален элемент, так как отца
         * у удаленного узла всё равно нет
         */
        .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT
    };
}

void
avl_tree_restore_sentinel_properties_after_insert
(
    avl_tree *tree,
    __avl_tree_node *inserted_node
)
{
    if (tree == NULL || inserted_node == NULL) 
    {
        fprintf(stderr, "avl_tree_restore_sentinel_properties_after_insert");
        exit(EXIT_FAILURE);
    }

    if (inserted_node == tree->__sentinel.root) 
    {
        tree->__sentinel.left = inserted_node;
        tree->__sentinel.right = inserted_node;
    }
    else 
    { 
        if (inserted_node->key < tree->__sentinel.left->key) {
            tree->__sentinel.left = inserted_node;
        }
        else if (inserted_node->key > tree->__sentinel.right->key) {
            tree->__sentinel.right = inserted_node;
        }
    }
}

avl_tree_ascending_path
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

    avl_tree_ascending_path ascending_result;
    if (node->balance == 1) // после инкремента баланс станет равен двум
    {
        if (node->left->balance == 1)
        {
            __avl_tree_node *new_subtree_root = __right_rotate(node);
            if (new_subtree_root->right == tree->__sentinel.root) {
                tree->__sentinel.root = new_subtree_root;
            }

            new_subtree_root->balance = 0;
            new_subtree_root->right->balance = 0;

            ascending_result.parent = NULL;
        }
        else // node->left->balance == -1 
        {
            int8_t balance_of_right_son_of_left_son = node->left->right->balance;

            __avl_tree_node *new_subtree_root = __right_rotate(__left_rotate(node->left)->parent);
            if (new_subtree_root->right == tree->__sentinel.root) {
                tree->__sentinel.root = new_subtree_root;
            }

            switch (balance_of_right_son_of_left_son)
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

            ascending_result.parent = NULL;
        }
    }
    else 
    {
        (node->balance)++;
        if (node->balance == 0 || node->parent == NULL) {
            ascending_result.parent = NULL;
        }
        else
        {
            if (node->parent->left == node) {
                ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
            }
            else {
                ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
            }
            ascending_result.parent = node->parent;
        }
    }

    return ascending_result;
}

avl_tree_ascending_path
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

    avl_tree_ascending_path ascending_result;
    if (node->balance == -1) // после декремента баланс станет равен минус двум
    {
        if (node->right->balance == -1)
        {
            __avl_tree_node *new_subtree_root = __left_rotate(node);
            if (new_subtree_root->left == tree->__sentinel.root) {
                tree->__sentinel.root = new_subtree_root;
            }

            new_subtree_root->balance = 0;
            new_subtree_root->left->balance = 0;
            
            ascending_result.parent = NULL;
        }
        else // node->balance == 1 
        {
            int8_t balance_of_left_son_of_right_son = node->right->left->balance;

            __avl_tree_node *new_subtree_root = __left_rotate(__right_rotate(node->right)->parent);
            if (new_subtree_root->left == tree->__sentinel.root) {
                tree->__sentinel.root = new_subtree_root;
            }

            switch (balance_of_left_son_of_right_son)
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

            ascending_result.parent = NULL;
        }
    }
    else 
    {
        (node->balance)--;
        if (node->balance == 0 || node->parent == NULL) {
            ascending_result.parent = NULL;
        }
        else
        {
            if (node->parent->left == node) {
                ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
            }
            else {
                ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
            }
            ascending_result.parent = node->parent;
        }
    }

    return ascending_result;
}

void
avl_tree_restore_tree_properties_after_insert
(
    avl_tree *tree,
    avl_tree_ascending_path insert_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_restore_tree_properties_after_insert");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result =
    {
        .parent = insert_result.parent,
        .child_side = insert_result.child_side
    };
    while (ascending_result.parent)
    {
        if (ascending_result.child_side == AVL_TREE_ASCENDING_CHILD_SIDE_LEFT) 
        {
            ascending_result 
                = avl_tree_restore_tree_properties_after_insert_up_on_the_left(tree, ascending_result.parent);
        }
        else 
        {
            ascending_result 
                = avl_tree_restore_tree_properties_after_insert_up_on_the_right(tree, ascending_result.parent);
        }
    }
}

avl_tree_ascending_path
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

    if (key < insert_node_parent->key) 
    {
        insert_node_parent->left = new_node;
        return (avl_tree_ascending_path)
        {
            .parent = insert_node_parent,
            .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT
        };
    }
    else 
    {
        insert_node_parent->right = new_node;
        return (avl_tree_ascending_path)
        {
            .parent = insert_node_parent,
            .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT
        };
    }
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
    avl_tree_ascending_path insert_result;
    if (find_result == NULL) {
        insert_result = avl_tree_insert_case_empty_tree(tree, key, value);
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
        insert_result = avl_tree_insert_case_non_empty_tree(tree, key, value, find_result);
    }

    __avl_tree_node *inserted_node;
    if (find_result == NULL) {
        inserted_node = tree->__sentinel.root;
    }
    else
    {
        if (key < find_result->key) {
            inserted_node = find_result->left;
        }
        else {
            inserted_node = find_result->right;
        }
    }
    avl_tree_restore_sentinel_properties_after_insert(tree, inserted_node);
    avl_tree_restore_tree_properties_after_insert(tree, insert_result);
    (tree->__size)++;
    
    avl_tree_iterator it;
    it.__tree = tree;
    it.__node = inserted_node;
    return it;
}

__avl_tree_node *
__avl_tree_find_max_in_left_subtree
(
    __avl_tree_node *node
)
{
    if (node == NULL)
    {
        fprintf(stderr, "avl_tree_find_max_in_left_subtree");
        exit(EXIT_FAILURE);
    }

    if (node->left == NULL) {
        return NULL;
    }
    __avl_tree_node *left_son = node->left;
    while (left_son->right) {
        left_son = left_son->right;
    }
    return left_son;
}

__avl_tree_node *
__avl_tree_find_min_in_right_subtree
(
    __avl_tree_node *node
)
{
    if (node == NULL)
    {
        fprintf(stderr, "avl_tree_find_min_in_right_subtree");
        exit(EXIT_FAILURE);
    }  

    if (node->right == NULL) {
        return NULL;
    }
    __avl_tree_node *right_son = node->right;
    while (right_son->left) {
        right_son = right_son->left;
    }
    return right_son;
}

avl_tree_ascending_path
avl_tree_restore_tree_properties_after_erase_up_on_the_left
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL || node == NULL)
    {
        fprintf(stderr, "avl_tree_restore_tree_properties_after_erase_up_on_the_left");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;
    if (node->balance == -1) // после декремента баланс станет равен минус двум
    {
        int8_t node_right_balance = node->right->balance;

        switch (node_right_balance)
        {
            case -1: case 0:
            {
                __avl_tree_node *new_subtree_root = __left_rotate(node);

                if (new_subtree_root->left == tree->__sentinel.root) {
                    tree->__sentinel.root = new_subtree_root;
                }

                new_subtree_root->balance = node_right_balance == -1 ? 0 : 1;
                new_subtree_root->left->balance = node_right_balance == -1 ? 0 : -1;

                if (node_right_balance == 0 || new_subtree_root->parent == NULL) {
                    ascending_result.parent = NULL;
                }
                else
                {
                    if (new_subtree_root->parent->left == new_subtree_root) {
                        ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
                    }
                    else {
                        ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
                    }
                    ascending_result.parent = new_subtree_root->parent;
                }
                break;
            }
            case 1:
            {
                int8_t balance_of_left_son_of_right_son = node->right->left->balance;

                __avl_tree_node *new_subtree_root = __left_rotate(__right_rotate(node->right)->parent);
                if (new_subtree_root->left == tree->__sentinel.root) {
                    tree->__sentinel.root = new_subtree_root;
                }

                switch (balance_of_left_son_of_right_son)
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

                if (new_subtree_root->parent == NULL) {
                    ascending_result.parent = NULL;
                }
                else
                {
                    if (new_subtree_root->parent->left == new_subtree_root) {
                        ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
                    }
                    else {
                        ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
                    }
                    ascending_result.parent = new_subtree_root->parent;
                }
                break;
            }
            default:
                return (avl_tree_ascending_path){0};
        }
    }
    else
    {
        (node->balance)--;
        if (node->balance == -1 || node->parent == NULL) {
            ascending_result.parent = NULL;
        }
        else 
        {
            if (node->parent->left == node) {
                ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
            }
            else {
                ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
            }
            ascending_result.parent = node->parent;
        }
    }

    return ascending_result;
}

avl_tree_ascending_path
avl_tree_restore_tree_properties_after_erase_up_on_the_right
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL || node == NULL)
    {
        fprintf(stderr, "avl_tree_restore_tree_properties_after_erase_up_on_the_right");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;
    if (node->balance == 1) // после инкремента баланс станет равен двум
    {
        int8_t node_left_balance = node->left->balance;

        switch (node_left_balance)
        {
            case 1: case 0:
            {
                __avl_tree_node *new_subtree_root = __right_rotate(node);

                if (new_subtree_root->right == tree->__sentinel.root) {
                    tree->__sentinel.root = new_subtree_root;
                }

                new_subtree_root->balance = node_left_balance == 1 ? 0 : -1;
                new_subtree_root->right->balance = node_left_balance == 1 ? 0 : 1;

                if (node_left_balance == 0 || new_subtree_root->parent == NULL) {
                    ascending_result.parent = NULL;
                }
                else
                {
                    if (new_subtree_root->parent->left == new_subtree_root) {
                        ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
                    }
                    else {
                        ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
                    }
                    ascending_result.parent = new_subtree_root->parent;
                }
                break;
            }
            case -1:
            {
                int8_t balance_of_right_son_of_left_son = node->left->right->balance;

                __avl_tree_node *new_subtree_root = __right_rotate(__left_rotate(node->left)->parent);
                if (new_subtree_root->right == tree->__sentinel.root) {
                    tree->__sentinel.root = new_subtree_root;
                }

                switch (balance_of_right_son_of_left_son)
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

                if (new_subtree_root->parent == NULL) {
                    ascending_result.parent = NULL;
                }
                else
                {
                    if (new_subtree_root->parent->left == new_subtree_root) {
                        ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
                    }
                    else {
                        ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
                    }
                    ascending_result.parent = new_subtree_root->parent;
                }
                break;
            }
            default:
                return (avl_tree_ascending_path){0};
        }
    }
    else
    {
        (node->balance)++;
        if (node->balance == 1 || node->parent == NULL) {
            ascending_result.parent = NULL;
        }
        else 
        {
            if (node->parent->left == node) {
                ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
            }
            else {
                ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
            }
            ascending_result.parent = node->parent;
        }
    }

    return ascending_result;
}

void
avl_tree_restore_tree_properties_after_erase
(
    avl_tree *tree,
    avl_tree_ascending_path erase_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_restore_tree_properties_after_erase");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result =
    {
        .parent = erase_result.parent,
        .child_side = erase_result.child_side
    };
    while (ascending_result.parent)
    {
        if (ascending_result.child_side == AVL_TREE_ASCENDING_CHILD_SIDE_LEFT) {
            ascending_result = avl_tree_restore_tree_properties_after_erase_up_on_the_left(tree, ascending_result.parent);
        }
        else {
            ascending_result = avl_tree_restore_tree_properties_after_erase_up_on_the_right(tree, ascending_result.parent);
        }
    }
}

avl_tree_ascending_path 
avl_tree_erase_case_one_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
);

avl_tree_ascending_path
avl_tree_erase_case_zero_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
);

avl_tree_ascending_path
avl_tree_erase_case_two_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL || erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_two_children");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *replacement_node = __avl_tree_find_min_in_right_subtree(erase_node);
    erase_node->key = replacement_node->key;
    erase_node->value = replacement_node->value;

    if (replacement_node->left || replacement_node->right) {
        return avl_tree_erase_case_one_children(tree, replacement_node);
    }
    else {
        return avl_tree_erase_case_zero_children(tree, replacement_node);
    }
}

avl_tree_ascending_path
avl_tree_erase_case_one_left_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL || erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_one_left_children");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *replacement_node = __avl_tree_find_max_in_left_subtree(erase_node);
    if (replacement_node == erase_node->left)
    {
        if (replacement_node->left) 
        {
            erase_node->left = replacement_node->left;
            replacement_node->left->parent = erase_node;
        }
        else {
            erase_node->left = NULL;
        }

        erase_node->key = replacement_node->key;
        erase_node->value = replacement_node->value;
        erase_node->balance = replacement_node->balance;

        free(replacement_node);

        avl_tree_ascending_path erase_result;
        if (erase_node->parent)
        {
            if (erase_node->parent->left == erase_node) {
                erase_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
            }
            else {
                erase_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
            }
            erase_result.parent = erase_node->parent;
        }
        else {
            erase_result.parent = NULL;
        }
        return erase_result;
    }
    else
    {
        erase_node->key = replacement_node->key;
        erase_node->value = replacement_node->value;

        if (replacement_node->left || replacement_node->right) {
            return avl_tree_erase_case_one_children(tree, replacement_node);
        }
        else {
            return avl_tree_erase_case_zero_children(tree, replacement_node);
        }
    }
}

avl_tree_ascending_path
avl_tree_erase_case_one_right_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL || erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_one_right_children");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *replacement_node = __avl_tree_find_min_in_right_subtree(erase_node);
    if (replacement_node == erase_node->right)
    {
        if (replacement_node->right) 
        {
            erase_node->right = replacement_node->right;
            replacement_node->right->parent = erase_node;
        }
        else {
            erase_node->right = NULL;
        }

        erase_node->key = replacement_node->key;
        erase_node->value = replacement_node->value;
        erase_node->balance = replacement_node->balance;

        free(replacement_node);

        avl_tree_ascending_path erase_result;
        if (erase_node->parent)
        {
            if (erase_node->parent->left == erase_node) {
                erase_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
            }
            else {
                erase_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
            }
            erase_result.parent = erase_node->parent;
        }
        else {
            erase_result.parent = NULL;
        }
        return erase_result;
    }
    else
    {
        erase_node->key = replacement_node->key;
        erase_node->value = replacement_node->value;

        if (replacement_node->left || replacement_node->right) {
            return avl_tree_erase_case_one_children(tree, replacement_node);
        }
        else {
            return avl_tree_erase_case_zero_children(tree, replacement_node);
        }
    }
}

avl_tree_ascending_path
avl_tree_erase_case_one_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL || erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_one_children");
        exit(EXIT_FAILURE);
    }

    if (erase_node->left) {
        return avl_tree_erase_case_one_left_children(tree, erase_node);
    }
    else {
        return avl_tree_erase_case_one_right_children(tree, erase_node);
    }
}

avl_tree_ascending_path
avl_tree_erase_case_zero_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL || erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_zero_children");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path erase_result;
    if (erase_node->parent) 
    {
        if (erase_node->parent->left == erase_node) 
        {
            erase_node->parent->left = NULL;
            erase_result = (avl_tree_ascending_path)
            {
                .parent = erase_node->parent,
                .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT
            };
        }
        else 
        {
            erase_node->parent->right = NULL;
            erase_result = (avl_tree_ascending_path)
            {
                .parent = erase_node->parent,
                .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT
            };
        }   
    }
    else
    {
        erase_result = (avl_tree_ascending_path)
        {
            .parent = NULL,
            /**
             * В данном случае не имеет значения, с какой стороны был удален элемент, так как отца
             * у удаленного узла всё равно нет
             */
            .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT 
        };
    }
    
    free(erase_node);
    return erase_result;
}

typedef struct avl_tree_erase_node_relatives
{
    __avl_tree_node *parent;
    __avl_tree_node *left;
    __avl_tree_node *right;
} avl_tree_erase_node_relatives;

typedef enum avl_tree_update_sentinel : uint8_t
{
    AVL_TREE_UPDATE_SENTINEL_LEFT,
    AVL_TREE_UPDATE_SENTINEL_RIGHT,
    AVL_TREE_UPDATE_SENTINEL_MAYBE_ROOT
} avl_tree_update_sentinel_node;

void
avl_tree_restore_sentinel_properties_after_erase
(
    avl_tree *tree,
    avl_tree_erase_node_relatives *relatives,
    avl_tree_update_sentinel_node update_sentinel_node
)
{
    if (tree == NULL || relatives == NULL) 
    {
        fprintf(stderr, "avl_tree_restore_sentinel_properties_after_erase");
        exit(EXIT_FAILURE);
    }

    if (relatives->parent == NULL && relatives->left == NULL && relatives->right == NULL)
    // Мы удалили последний элемент из дерева (корень)
    {
        tree->__sentinel.left = NULL;
        tree->__sentinel.root = NULL;
        tree->__sentinel.right = NULL;
    }
    else if (update_sentinel_node == AVL_TREE_UPDATE_SENTINEL_LEFT)
    {
        if (relatives->right) {
            tree->__sentinel.left = relatives->right;
        }
        else {
            tree->__sentinel.left = relatives->parent;
        }
    }
    else if (update_sentinel_node == AVL_TREE_UPDATE_SENTINEL_RIGHT)
    {
        if (relatives->left) {
            tree->__sentinel.right = relatives->left;
        }
        else {
            tree->__sentinel.right = relatives->parent;
        }
    }
    else if (tree->__sentinel.root->right == NULL) {
        tree->__sentinel.right = tree->__sentinel.root;
    }
    else if (tree->__sentinel.root->left == NULL) {
        tree->__sentinel.left = tree->__sentinel.root;
    }
}

void
avl_tree_erase
(
    avl_tree *tree,
    int key
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_erase");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *node = __avl_tree_find(tree, key);
    if (node == NULL || node->key != key) {
        return;
    }

    avl_tree_update_sentinel_node update_sentinel_node;
    if (node == tree->__sentinel.left) {
        update_sentinel_node = AVL_TREE_UPDATE_SENTINEL_LEFT;
    }
    else if (node == tree->__sentinel.right) {
        update_sentinel_node = AVL_TREE_UPDATE_SENTINEL_RIGHT;
    }
    else {
        update_sentinel_node = AVL_TREE_UPDATE_SENTINEL_MAYBE_ROOT;
    }
    
    avl_tree_erase_node_relatives relatives = 
    {
        .parent = node->parent,
        .left = node->left,
        .right = node->right 
    };

    avl_tree_ascending_path erase_result;
    if (node->left && node->right) {
        erase_result = avl_tree_erase_case_two_children(tree, node);
    }
    else if (node->left || node->right) {
        erase_result = avl_tree_erase_case_one_children(tree, node);
    }
    else {
        erase_result = avl_tree_erase_case_zero_children(tree, node);
    }

    avl_tree_restore_sentinel_properties_after_erase(tree, &relatives, update_sentinel_node);
    avl_tree_restore_tree_properties_after_erase(tree, erase_result);
    (tree->__size)--;
}
