#include <trees/avl_tree.h>

#include <iso646.h>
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

avl_tree
avl_tree_create(void)
{
    return (avl_tree){0};
}

void
avl_tree_destroy
(
    avl_tree *tree
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_destroy");
        exit(EXIT_FAILURE);
    }

    if (tree->__root not_eq NULL) {
        __tree_destroy_helper((__tree_node_base *)(tree->__root));
    }
}

__avl_tree_node *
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

    __avl_tree_node *node = (__avl_tree_node *)__tree_find_or_parent((__tree_node_base *)tree->__root, key);
    return node and node->node_base.key == key ? node : NULL;
}

static avl_tree_ascending_path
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
    new_node->node_base = (__tree_node_base)
    {
        .parent = NULL,
        .key = key,
        .value = value
    };

    tree->__root = new_node;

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

static avl_tree_ascending_path
avl_tree_rebalance_after_insert_up_on_the_left_right_rotate
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert_up_on_the_left_right_rotate");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    __avl_tree_node *new_subtree_root = (__avl_tree_node *)__tree_right_rotate(&node->node_base);
    if (new_subtree_root->node_base.right == (__tree_node_base *)tree->__root) {
        tree->__root = new_subtree_root;
    }

    new_subtree_root->balance = 0;
    ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;

    ascending_result.parent = NULL;

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_insert_up_on_the_left_left_right_rotate
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert_up_on_the_left_left_right_rotate");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    int8_t balance_of_right_son_of_left_son = ((__avl_tree_node *)(node->node_base.left->right))->balance;

    __avl_tree_node *new_subtree_root
        = (__avl_tree_node *)__tree_right_rotate(__tree_left_rotate(node->node_base.left)->parent);
    if (new_subtree_root->node_base.right == (__tree_node_base *)tree->__root) {
        tree->__root = new_subtree_root;
    }

    switch (balance_of_right_son_of_left_son)
    {
        case -1:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 1;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;
            break;
        case 0:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;
            break;
        case 1:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = -1;
            break;
        default:
            break;
    }
    new_subtree_root->balance = 0;

    ascending_result.parent = NULL;

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_insert_up_on_the_left_without_rotation
(
    __avl_tree_node *node
)
{
    if (node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert_up_on_the_left_without_rotation");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    (node->balance)++;
    if (node->balance == 0 or node->node_base.parent == NULL) {
        ascending_result.parent = NULL;
    }
    else
    {
        if (node->node_base.parent->left == (__tree_node_base *)node) {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }
        ascending_result.parent = (__avl_tree_node *)node->node_base.parent;
    }

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_insert_up_on_the_left
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert_up_on_the_left");
        exit(EXIT_FAILURE);
    }

    if (node->balance == 1) // после инкремента баланс станет равен двум
    {
        int8_t node_left_balance = ((__avl_tree_node *)(node->node_base.left))->balance;

        switch (node_left_balance)
        {
            case 1:
                return avl_tree_rebalance_after_insert_up_on_the_left_right_rotate(tree, node);
            case -1:
                return avl_tree_rebalance_after_insert_up_on_the_left_left_right_rotate(tree, node);
            default:
                return (avl_tree_ascending_path){0};
        }
    }
    return avl_tree_rebalance_after_insert_up_on_the_left_without_rotation(node);
}

static avl_tree_ascending_path
avl_tree_rebalance_after_insert_up_on_the_right_left_rotate
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert_up_on_the_right_left_rotate");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    __avl_tree_node *new_subtree_root = (__avl_tree_node *)__tree_left_rotate(&node->node_base);
    if (new_subtree_root->node_base.left == (__tree_node_base *)tree->__root) {
        tree->__root = new_subtree_root;
    }

    new_subtree_root->balance = 0;
    ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;

    ascending_result.parent = NULL;

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_insert_up_on_the_right_right_left_rotate
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert_up_on_the_right_right_left_rotate");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    int8_t balance_of_left_son_of_right_son = ((__avl_tree_node *)(node->node_base.right->left))->balance;

    __avl_tree_node *new_subtree_root
        = (__avl_tree_node *)__tree_left_rotate(__tree_right_rotate(node->node_base.right)->parent);
    if (new_subtree_root->node_base.left == (__tree_node_base *)tree->__root) {
        tree->__root = new_subtree_root;
    }

    switch (balance_of_left_son_of_right_son)
    {
        case -1:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 1;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;
            break;
        case 0:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;
            break;
        case 1:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = -1;
            break;
        default:
            break;
    }
    new_subtree_root->balance = 0;

    ascending_result.parent = NULL;

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_insert_up_on_the_right_without_rotation
(
    __avl_tree_node *node
)
{
    if (node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert_up_on_the_right_without_rotation");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    (node->balance)--;
    if (node->balance == 0 or node->node_base.parent == NULL) {
        ascending_result.parent = NULL;
    }
    else
    {
        if (node->node_base.parent->left == (__tree_node_base *)node) {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }
        ascending_result.parent = (__avl_tree_node *)node->node_base.parent;
    }

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_insert_up_on_the_right
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert_up_on_the_right");
        exit(EXIT_FAILURE);
    }

    if (node->balance == -1) // после декремента баланс станет равен минус двум
    {
        int8_t node_right_balance = ((__avl_tree_node *)(node->node_base.right))->balance;

        switch (node_right_balance)
        {
            case -1:
                return avl_tree_rebalance_after_insert_up_on_the_right_left_rotate(tree, node);
            case 1:
                return avl_tree_rebalance_after_insert_up_on_the_right_right_left_rotate(tree, node);
            default:
                return (avl_tree_ascending_path){0};
        }
    }
    return avl_tree_rebalance_after_insert_up_on_the_right_without_rotation(node);
}

static void
avl_tree_rebalance_after_insert
(
    avl_tree *tree,
    avl_tree_ascending_path insert_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_insert");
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
                = avl_tree_rebalance_after_insert_up_on_the_left(tree, ascending_result.parent);
        }
        else 
        {
            ascending_result 
                = avl_tree_rebalance_after_insert_up_on_the_right(tree, ascending_result.parent);
        }
    }
}

static avl_tree_ascending_path
avl_tree_insert_case_non_empty_tree
(
    avl_tree *tree,
    int key,
    int value,
    __avl_tree_node *insert_node_parent /* родитель нового вставляемого узла */
)
{
    if (tree == NULL or insert_node_parent == NULL) 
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
    new_node->node_base = (__tree_node_base)
    {
        .parent = (__tree_node_base *)insert_node_parent,
        .key = key,
        .value = value
    };

    if (key < insert_node_parent->node_base.key) 
    {
        insert_node_parent->node_base.left = (__tree_node_base *)new_node;
        return (avl_tree_ascending_path)
        {
            .parent = insert_node_parent,
            .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT
        };
    }
    else 
    {
        insert_node_parent->node_base.right = (__tree_node_base *)new_node;
        return (avl_tree_ascending_path)
        {
            .parent = insert_node_parent,
            .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT
        };
    }
}

// TODO добавить в предусловия некоторых функций доскональные проверки. если функция удаляет узел с двумя сыновьями
// то надо проверить что у узла действительно два сына и тд

// TODO убрать функцию вставки в пустое дерево и свести все к одной функции

// TODO пересмотреть удаление узла с одним элементом, возможно там без рекурсии можно обойтись
__avl_tree_node *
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

    __avl_tree_node *find_result = (__avl_tree_node *)__tree_find_or_parent((__tree_node_base *)tree->__root, key);
    avl_tree_ascending_path insert_result;
    if (find_result == NULL) {
        insert_result = avl_tree_insert_case_empty_tree(tree, key, value);
    }
    else if (find_result->node_base.key == key)
    {
        return find_result;
    }
    else {
        insert_result = avl_tree_insert_case_non_empty_tree(tree, key, value, find_result);
    }

    __avl_tree_node *inserted_node;
    if (find_result == NULL) {
        inserted_node = tree->__root;
    }
    else
    {
        if (key < find_result->node_base.key) {
            inserted_node = (__avl_tree_node *)(find_result->node_base.left);
        }
        else {
            inserted_node = (__avl_tree_node *)(find_result->node_base.right);
        }
    }
    avl_tree_rebalance_after_insert(tree, insert_result);
    (tree->__size)++;

    return inserted_node;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_erase_up_on_the_left_left_rotate
(
    avl_tree *tree,
    __avl_tree_node *node,
    int8_t node_right_balance 
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase_up_on_the_left_left_rotate");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    __avl_tree_node *new_subtree_root = (__avl_tree_node *)__tree_left_rotate(&node->node_base);

    if ((__avl_tree_node *)(new_subtree_root->node_base.left) == tree->__root) {
        tree->__root = new_subtree_root;
    }

    new_subtree_root->balance = node_right_balance == -1 ? 0 : 1;
    ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = node_right_balance == -1 ? 0 : -1;

    if (node_right_balance == 0 or new_subtree_root->node_base.parent == NULL) {
        ascending_result.parent = NULL;
    }
    else
    {
        if (new_subtree_root->node_base.parent->left == (__tree_node_base *)new_subtree_root) {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }
        ascending_result.parent = (__avl_tree_node *)new_subtree_root->node_base.parent;
    }

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_erase_up_on_the_left_right_left_rotate
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase_up_on_the_left_right_left_rotate");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    int8_t balance_of_left_son_of_right_son = ((__avl_tree_node *)(node->node_base.right->left))->balance;

    __avl_tree_node *new_subtree_root 
        = (__avl_tree_node *)__tree_left_rotate(__tree_right_rotate(node->node_base.right)->parent);
    if (new_subtree_root->node_base.left == (__tree_node_base *)tree->__root) {
        tree->__root = new_subtree_root;
    }

    switch (balance_of_left_son_of_right_son)
    {
        case -1:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 1;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;
            break;
        case 0:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;
            break;
        case 1:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = -1;
            break;
        default:
            break;
    }
    new_subtree_root->balance = 0;

    if (new_subtree_root->node_base.parent == NULL) {
        ascending_result.parent = NULL;
    }
    else
    {
        if (new_subtree_root->node_base.parent->left == (__tree_node_base *)new_subtree_root) {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }
        ascending_result.parent = (__avl_tree_node *)new_subtree_root->node_base.parent;
    }

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_erase_up_on_the_left_without_rotation
(
    __avl_tree_node *node 
)
{
    if (node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase_up_on_the_left_without_rotation");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    (node->balance)--;
    if (node->balance == -1 or node->node_base.parent == NULL) {
        ascending_result.parent = NULL;
    }
    else 
    {
        if (node->node_base.parent->left == (__tree_node_base *)node) {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }
        ascending_result.parent = (__avl_tree_node *)node->node_base.parent;
    }

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_erase_up_on_the_left
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase_up_on_the_left");
        exit(EXIT_FAILURE);
    }

    if (node->balance == -1) // после декремента баланс станет равен минус двум
    {
        int8_t node_right_balance = ((__avl_tree_node *)(node->node_base.right))->balance;

        switch (node_right_balance)
        {
            case -1: case 0: 
                return avl_tree_rebalance_after_erase_up_on_the_left_left_rotate(tree, node, node_right_balance);
            case 1:
                return avl_tree_rebalance_after_erase_up_on_the_left_right_left_rotate(tree, node);
            default:
                return (avl_tree_ascending_path){0};
        }
    }
    return avl_tree_rebalance_after_erase_up_on_the_left_without_rotation(node);
}

static avl_tree_ascending_path
avl_tree_rebalance_after_erase_up_on_the_right_right_rotate
(
    avl_tree *tree,
    __avl_tree_node *node,
    int8_t node_left_balance 
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase_up_on_the_right_right_rotate");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    __avl_tree_node *new_subtree_root = (__avl_tree_node *)__tree_right_rotate(&node->node_base);

    if (new_subtree_root->node_base.right == (__tree_node_base *)tree->__root) {
        tree->__root = new_subtree_root;
    }

    new_subtree_root->balance = node_left_balance == 1 ? 0 : -1;
    ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = node_left_balance == 1 ? 0 : 1;

    if (node_left_balance == 0 or new_subtree_root->node_base.parent == NULL) {
        ascending_result.parent = NULL;
    }
    else
    {
        if (new_subtree_root->node_base.parent->left == (__tree_node_base *)new_subtree_root) {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }
        ascending_result.parent = (__avl_tree_node *)new_subtree_root->node_base.parent;
    }

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_erase_up_on_the_right_left_right_rotate
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase_up_on_the_right_left_right_rotate");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    int8_t balance_of_right_son_of_left_son = ((__avl_tree_node *)(node->node_base.left->right))->balance;

    __avl_tree_node *new_subtree_root = 
        (__avl_tree_node *)__tree_right_rotate(__tree_left_rotate(node->node_base.left)->parent);
    if (new_subtree_root->node_base.right == (__tree_node_base *)tree->__root) {
        tree->__root = new_subtree_root;
    }

    switch (balance_of_right_son_of_left_son)
    {
        case -1:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 1;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;
            break;
        case 0:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = 0;
            break;
        case 1:
            ((__avl_tree_node *)(new_subtree_root->node_base.left))->balance = 0;
            ((__avl_tree_node *)(new_subtree_root->node_base.right))->balance = -1;
            break;
        default:
            break;
    }
    new_subtree_root->balance = 0;

    if (new_subtree_root->node_base.parent == NULL) {
        ascending_result.parent = NULL;
    }
    else
    {
        if (new_subtree_root->node_base.parent->left == (__tree_node_base *)new_subtree_root) {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }
        ascending_result.parent = (__avl_tree_node *)new_subtree_root->node_base.parent;
    }

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_erase_up_on_the_right_without_rotation
(
    __avl_tree_node *node
)
{
    if (node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase_up_on_the_right_without_rotation");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path ascending_result;

    (node->balance)++;
    if (node->balance == 1 or node->node_base.parent == NULL) {
        ascending_result.parent = NULL;
    }
    else 
    {
        if (node->node_base.parent->left == (__tree_node_base *)node) {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else {
            ascending_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }
        ascending_result.parent = (__avl_tree_node *)node->node_base.parent;
    }

    return ascending_result;
}

static avl_tree_ascending_path
avl_tree_rebalance_after_erase_up_on_the_right
(
    avl_tree *tree,
    __avl_tree_node *node
)
{
    if (tree == NULL or node == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase_up_on_the_right");
        exit(EXIT_FAILURE);
    }

    if (node->balance == 1) // после инкремента баланс станет равен двум
    {
        int8_t node_left_balance = ((__avl_tree_node *)(node->node_base.left))->balance;

        switch (node_left_balance)
        {
            case 1: case 0:
                return avl_tree_rebalance_after_erase_up_on_the_right_right_rotate(tree, node, node_left_balance);
            case -1:
                return avl_tree_rebalance_after_erase_up_on_the_right_left_right_rotate(tree, node);
            default:
                return (avl_tree_ascending_path){0};
        }
    }
    return avl_tree_rebalance_after_erase_up_on_the_right_without_rotation(node);
}

static void
avl_tree_rebalance_after_erase
(
    avl_tree *tree,
    avl_tree_ascending_path erase_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "avl_tree_rebalance_after_erase");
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
            ascending_result = avl_tree_rebalance_after_erase_up_on_the_left(tree, ascending_result.parent);
        }
        else {
            ascending_result = avl_tree_rebalance_after_erase_up_on_the_right(tree, ascending_result.parent);
        }
    }
}

static avl_tree_ascending_path 
avl_tree_erase_case_one_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
);

static avl_tree_ascending_path
avl_tree_erase_case_zero_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
);

static avl_tree_ascending_path
avl_tree_erase_case_two_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL or erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_two_children");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *replacement_node = (__avl_tree_node *)__tree_find_min_in_right_subtree(&erase_node->node_base);
    erase_node->node_base.key = replacement_node->node_base.key;
    erase_node->node_base.value = replacement_node->node_base.value;

    if (replacement_node->node_base.left or replacement_node->node_base.right) {
        return avl_tree_erase_case_one_children(tree, replacement_node);
    }
    else {
        return avl_tree_erase_case_zero_children(tree, replacement_node);
    }
}

static avl_tree_ascending_path
avl_tree_erase_case_one_left_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL or erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_one_left_children");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *replacement_node = (__avl_tree_node *)__tree_find_max_in_left_subtree(&erase_node->node_base);
    if (replacement_node == (__avl_tree_node *)erase_node->node_base.left)
    {
        if (replacement_node->node_base.left) 
        {
            erase_node->node_base.left = replacement_node->node_base.left;
            replacement_node->node_base.left->parent = (__tree_node_base *)erase_node;
        }
        else {
            erase_node->node_base.left = NULL;
        }

        erase_node->node_base.key = replacement_node->node_base.key;
        erase_node->node_base.value = replacement_node->node_base.value;
        erase_node->balance = replacement_node->balance;

        free(replacement_node);

        avl_tree_ascending_path erase_result;
        if (erase_node->node_base.parent)
        {
            if (erase_node->node_base.parent->left == (__tree_node_base *)erase_node) {
                erase_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
            }
            else {
                erase_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
            }
            erase_result.parent = (__avl_tree_node *)erase_node->node_base.parent;
        }
        else {
            erase_result.parent = NULL;
        }
        return erase_result;
    }
    else
    {
        erase_node->node_base.key = replacement_node->node_base.key;
        erase_node->node_base.value = replacement_node->node_base.value;

        if (replacement_node->node_base.left or replacement_node->node_base.right) {
            return avl_tree_erase_case_one_children(tree, replacement_node);
        }
        else {
            return avl_tree_erase_case_zero_children(tree, replacement_node);
        }
    }
}

static avl_tree_ascending_path
avl_tree_erase_case_one_right_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL or erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_one_right_children");
        exit(EXIT_FAILURE);
    }

    __avl_tree_node *replacement_node = (__avl_tree_node *)__tree_find_min_in_right_subtree(&erase_node->node_base);
    if (replacement_node == (__avl_tree_node *)(erase_node->node_base.right))
    {
        if (replacement_node->node_base.right) 
        {
            erase_node->node_base.right = replacement_node->node_base.right;
            replacement_node->node_base.right->parent = (__tree_node_base *)erase_node;
        }
        else {
            erase_node->node_base.right = NULL;
        }

        erase_node->node_base.key = replacement_node->node_base.key;
        erase_node->node_base.value = replacement_node->node_base.value;
        erase_node->balance = replacement_node->balance;

        free(replacement_node);

        avl_tree_ascending_path erase_result;
        if (erase_node->node_base.parent)
        {
            if (erase_node->node_base.parent->left == (__tree_node_base *)erase_node) {
                erase_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT;
            }
            else {
                erase_result.child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT;
            }
            erase_result.parent = (__avl_tree_node *)erase_node->node_base.parent;
        }
        else {
            erase_result.parent = NULL;
        }
        return erase_result;
    }
    else
    {
        erase_node->node_base.key = replacement_node->node_base.key;
        erase_node->node_base.value = replacement_node->node_base.value;

        if (replacement_node->node_base.left or replacement_node->node_base.right) {
            return avl_tree_erase_case_one_children(tree, replacement_node);
        }
        else {
            return avl_tree_erase_case_zero_children(tree, replacement_node);
        }
    }
}

static avl_tree_ascending_path
avl_tree_erase_case_one_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL or erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_one_children");
        exit(EXIT_FAILURE);
    }

    if (erase_node->node_base.left) {
        return avl_tree_erase_case_one_left_children(tree, erase_node);
    }
    else {
        return avl_tree_erase_case_one_right_children(tree, erase_node);
    }
}

static avl_tree_ascending_path
avl_tree_erase_case_zero_children
(
    avl_tree *tree,
    __avl_tree_node *erase_node
)
{
    if (tree == NULL or erase_node == NULL)
    {
        fprintf(stderr, "avl_tree_erase_case_zero_children");
        exit(EXIT_FAILURE);
    }

    avl_tree_ascending_path erase_result;
    if (erase_node->node_base.parent) 
    {
        if (erase_node->node_base.parent->left == (__tree_node_base *)erase_node) 
        {
            erase_node->node_base.parent->left = NULL;
            erase_result = (avl_tree_ascending_path)
            {
                .parent = (__avl_tree_node *)erase_node->node_base.parent,
                .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_LEFT
            };
        }
        else 
        {
            erase_node->node_base.parent->right = NULL;
            erase_result = (avl_tree_ascending_path)
            {
                .parent = (__avl_tree_node *)erase_node->node_base.parent,
                .child_side = AVL_TREE_ASCENDING_CHILD_SIDE_RIGHT
            };
        }   
    }
    else
    {
        tree->__root = NULL;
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

    __avl_tree_node *node = avl_tree_find(tree, key);
    if (node == NULL) {
        return;
    }

    avl_tree_ascending_path erase_result;
    if (node->node_base.left and node->node_base.right) {
        erase_result = avl_tree_erase_case_two_children(tree, node);
    }
    else if (node->node_base.left or node->node_base.right) {
        erase_result = avl_tree_erase_case_one_children(tree, node);
    }
    else {
        erase_result = avl_tree_erase_case_zero_children(tree, node);
    }

    avl_tree_rebalance_after_erase(tree, erase_result);
    (tree->__size)--;
}
