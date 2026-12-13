#include <trees/rb_tree.h>

#include <stdio.h>

static __rb_tree_node *
rb_tree_node_create
(
    int key,
    int value
)
{
    __rb_tree_node *node = (__rb_tree_node *)malloc(sizeof(__rb_tree_node));
    if (node == NULL)
    {
        fprintf(stderr, "malloc fail");
        exit(EXIT_FAILURE);
    }

    node->color = RB_TREE_NODE_COLOR_RED;
    node->node_base = (__tree_node_base) 
    {
        .key = key,
        .value = value,
        .parent = NULL,
        .left = NULL,
        .right = NULL 
    };

    return node;
}

rb_tree
rb_tree_create(void)
{
    return (rb_tree){0};
}

void
rb_tree_destroy
(
    rb_tree *tree
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_destroy");
        exit(EXIT_FAILURE);
    }

    if (tree->__root != NULL) {
        __tree_destroy_helper((__tree_node_base *)(tree->__root));
    }
}

static __rb_tree_node * 
rb_tree_insert_raw
(
    rb_tree *tree,
    int key,
    int value,
    __tree_node_base *find_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_insert_raw");
        exit(EXIT_FAILURE);
    }

    __rb_tree_node *inserted_node = rb_tree_node_create(key, value);
    if (find_result == NULL) {
        tree->__root = inserted_node;
    }
    else 
    {
        if (key < find_result->key) {
            find_result->left = (__tree_node_base *)inserted_node;
        }
        else {
            find_result->right = (__tree_node_base *)inserted_node;
        }
        inserted_node->node_base.parent = find_result;
    }

    return inserted_node;
}

static void
rb_tree_rebalance_after_insert_parent_on_the_left
(
    rb_tree *tree,
    __rb_tree_node *inserted_node,
    __rb_tree_node *parent,
    __rb_tree_node *grandpa
)
{
    if (parent->node_base.right == (__tree_node_base *)inserted_node)
    /* Вставленный узел является правым ребёнком */
    {
        __tree_left_rotate((__tree_node_base *)parent);
    }

    __tree_node_base *rotation_result = __tree_right_rotate((__tree_node_base *)grandpa);
    ((__rb_tree_node *)rotation_result)->color = RB_TREE_NODE_COLOR_BLACK;
    ((__rb_tree_node *)(rotation_result->right))->color = RB_TREE_NODE_COLOR_RED;

    if (tree->__root == (__rb_tree_node *)(rotation_result->right)) {
        tree->__root = (__rb_tree_node *)rotation_result;
    }
}

static void
rb_tree_rebalance_after_insert_parent_on_the_right
(
    rb_tree *tree,
    __rb_tree_node *inserted_node,
    __rb_tree_node *parent,
    __rb_tree_node *grandpa
)
{
    if (parent->node_base.left == (__tree_node_base *)inserted_node)
    /* Вставленный узел является левым ребёнком */
    {
        __tree_right_rotate((__tree_node_base *)parent);
    }

    __tree_node_base *rotation_result = __tree_left_rotate((__tree_node_base *)grandpa);
    ((__rb_tree_node *)rotation_result)->color = RB_TREE_NODE_COLOR_BLACK;
    ((__rb_tree_node *)(rotation_result->left))->color = RB_TREE_NODE_COLOR_RED;

    if (tree->__root == (__rb_tree_node *)(rotation_result->left)) {
        tree->__root = (__rb_tree_node *)rotation_result;
    }
}

static void
rb_tree_rebalance_after_insert
(
    rb_tree *tree,
    __rb_tree_node *inserted_node
)
{
    if (tree == NULL || inserted_node == NULL)
    {
        fprintf(stderr, "rb_tree_rebalance_after_insert");
        exit(EXIT_FAILURE);
    }

    __rb_tree_node *parent = (__rb_tree_node *)(inserted_node->node_base.parent);
    if (inserted_node->color == RB_TREE_NODE_COLOR_RED && 
        parent && parent->color == RB_TREE_NODE_COLOR_RED)
    {
        __rb_tree_node *grandpa = (__rb_tree_node *)(inserted_node->node_base.parent->parent);
        __rb_tree_node *uncle;
        if (grandpa->node_base.left == (__tree_node_base *)parent) {
            uncle = (__rb_tree_node *)(grandpa->node_base.right);
        }
        else {
            uncle = (__rb_tree_node *)(grandpa->node_base.left);
        }

        if (uncle && uncle->color == RB_TREE_NODE_COLOR_RED)
        {
            parent->color = RB_TREE_NODE_COLOR_BLACK;
            uncle->color = RB_TREE_NODE_COLOR_BLACK;
            grandpa->color = RB_TREE_NODE_COLOR_RED;

            rb_tree_rebalance_after_insert(tree, grandpa);
        }
        else
        /* Дядя черный */
        {
            if (grandpa->node_base.left == (__tree_node_base *)parent)
            /* Отец является левым ребёнком */
            {
                rb_tree_rebalance_after_insert_parent_on_the_left(tree, inserted_node, parent, grandpa);
            }
            else
            /* Отец является правым ребёнком */
            {
                rb_tree_rebalance_after_insert_parent_on_the_right(tree, inserted_node, parent, grandpa);
            }
        }
    }
}

__rb_tree_node *
rb_tree_insert
(
    rb_tree *tree,
    int key,
    int value
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_insert");
        exit(EXIT_FAILURE);
    }

    __tree_node_base *find_result = __tree_find_or_parent((__tree_node_base *)(tree->__root), key);
    if (find_result == NULL || find_result->key != key) 
    {
        __rb_tree_node *inserted_node = rb_tree_insert_raw(tree, key, value, find_result);
        rb_tree_rebalance_after_insert(tree, inserted_node);
        tree->__root->color = RB_TREE_NODE_COLOR_BLACK;
        (tree->__size)++;
        return inserted_node;
    }
    return (__rb_tree_node *)find_result;
}
