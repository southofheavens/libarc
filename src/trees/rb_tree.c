#include <trees/rb_tree.h>

#include <iso646.h>
#include <stdio.h>
#include <stdbool.h>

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

    if (tree->__root not_eq NULL) {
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
    if (tree == NULL or inserted_node == NULL)
    {
        fprintf(stderr, "rb_tree_rebalance_after_insert");
        exit(EXIT_FAILURE);
    }

    __rb_tree_node *parent = (__rb_tree_node *)(inserted_node->node_base.parent);
    if (inserted_node->color == RB_TREE_NODE_COLOR_RED and 
        parent and parent->color == RB_TREE_NODE_COLOR_RED)
    {
        __rb_tree_node *grandpa = (__rb_tree_node *)(inserted_node->node_base.parent->parent);
        __rb_tree_node *uncle;
        if (grandpa->node_base.left == (__tree_node_base *)parent) {
            uncle = (__rb_tree_node *)(grandpa->node_base.right);
        }
        else {
            uncle = (__rb_tree_node *)(grandpa->node_base.left);
        }

        if (uncle and uncle->color == RB_TREE_NODE_COLOR_RED)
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
    if (find_result == NULL or find_result->key not_eq key) 
    {
        __rb_tree_node *inserted_node = rb_tree_insert_raw(tree, key, value, find_result);
        rb_tree_rebalance_after_insert(tree, inserted_node);
        tree->__root->color = RB_TREE_NODE_COLOR_BLACK;
        (tree->__size)++;
        return inserted_node;
    }
    return (__rb_tree_node *)find_result;
}

// удаление красной вершины без детей

// удаление черной вершины без детей

// удаление черной вершины с красным ребенком

// удаление вершины с двумя детьми

typedef enum rb_tree_type_of_rebalancing : uint8_t
{
    RB_TREE_TYPE_OF_REBALANCING_NOT_NEEDED,
    RB_TREE_TYPE_OF_REBALANCING_RED_BROTHER_WITH_BLACK_CHILDREN, 
    RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_BLACK_CHILDREN,
    RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_RED_INNER_SON,  /* внутренний сын брата */
    RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_RED_OUTER_SON,  /* внешний сын брата */
    RB_TREE_TYPE_OF_REBALANCING_ERASE_BLACK_NODE_WITH_RED_SON      /* удаление черной вершины с одним красным сыном */
} rb_tree_type_of_rebalancing;

typedef enum rb_tree_ascending_child_side : uint8_t
{
    RB_TREE_ASCENDING_CHILD_SIDE_LEFT,
    RB_TREE_ASCENDING_CHILD_SIDE_RIGHT
} rb_tree_ascending_child_side;

typedef struct rb_tree_erase_result
{
    __rb_tree_node *parent_of_erase_node;
    rb_tree_type_of_rebalancing type_of_rebalancing : 3;   
    rb_tree_ascending_child_side ascending_child_side : 1;
} rb_tree_erase_result;

static rb_tree_erase_result
rb_tree_erase_case_red_node_with_zero_children
(
    rb_tree *tree,
    __tree_node_base *erase_node
)
{
    if (tree == NULL or erase_node == NULL or erase_node->left or erase_node->right or
        ((__rb_tree_node *)erase_node)->color not_eq RB_TREE_NODE_COLOR_RED)
    {
        fprintf(stderr, "rb_tree_erase_case_red_node_with_zero_children");
        exit(EXIT_FAILURE);
    }

    if (erase_node->parent->left == erase_node) {
        erase_node->parent->left = NULL;
    }
    else {
        erase_node->parent->right = NULL;
    }

    free(erase_node);

    return (rb_tree_erase_result)
    {
        .type_of_rebalancing = RB_TREE_TYPE_OF_REBALANCING_NOT_NEEDED
    };
}

static rb_tree_erase_result
rb_tree_determine_rebalancing
(
    __rb_tree_node *parent,
    rb_tree_ascending_child_side side
)
{
    bool left = side == RB_TREE_ASCENDING_CHILD_SIDE_LEFT;
    if (parent == NULL or (left ? parent->node_base.right : parent->node_base.left) == NULL)
    {
        fprintf(stderr, "rb_tree_determine_rebalancing");
        exit(EXIT_FAILURE);
    }

    const __tree_node_base *brother = left ? parent->node_base.right : parent->node_base.left;
    const __tree_node_base *inner = left ? brother->left : brother->right;
    const __tree_node_base *outer = left ? brother->right : brother->left;
    rb_tree_erase_result result = 
    {
        .parent_of_erase_node = parent,
        .ascending_child_side = side
    };

    if (((const __rb_tree_node *)brother)->color == RB_TREE_NODE_COLOR_RED) {
        result.type_of_rebalancing = RB_TREE_TYPE_OF_REBALANCING_RED_BROTHER_WITH_BLACK_CHILDREN;
    }
    else if (inner and ((const __rb_tree_node *)inner)->color == RB_TREE_NODE_COLOR_RED) {
        result.type_of_rebalancing = RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_RED_INNER_SON;
    }
    else if (outer and ((const __rb_tree_node *)outer)->color == RB_TREE_NODE_COLOR_RED) {
        result.type_of_rebalancing = RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_RED_OUTER_SON;
    }
    else {
        result.type_of_rebalancing = RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_BLACK_CHILDREN;
    }
    return result;
}

static rb_tree_erase_result
rb_tree_erase_case_black_node_with_zero_children
(
    rb_tree *tree,
    __tree_node_base *erase_node
)
{
    if (tree == NULL or erase_node == NULL or erase_node->left or erase_node->right or
        ((__rb_tree_node *)erase_node)->color not_eq RB_TREE_NODE_COLOR_BLACK)
    {
        fprintf(stderr, "rb_tree_erase_case_black_node_with_zero_children");
        exit(EXIT_FAILURE);
    }

    if (erase_node == (__tree_node_base *)(tree->__root)) 
    {
        free(tree->__root);
        tree->__root = NULL;
        return (rb_tree_erase_result)
        {
            .parent_of_erase_node = NULL,
            .type_of_rebalancing = RB_TREE_TYPE_OF_REBALANCING_NOT_NEEDED
        };
    }
    else
    {
        __tree_node_base *parent = erase_node->parent;
        bool left = parent->left == erase_node;
        rb_tree_erase_result erase_result = rb_tree_determine_rebalancing(
            (__rb_tree_node *)parent,
            left ? RB_TREE_ASCENDING_CHILD_SIDE_LEFT : RB_TREE_ASCENDING_CHILD_SIDE_RIGHT
        );
        if (left) {
            parent->left = NULL;
        }
        else {
            parent->right = NULL;
        }

        free(erase_node);
        return erase_result;
    }
}

static rb_tree_erase_result
rb_tree_erase_case_black_node_with_red_son
(
    rb_tree *tree,
    __tree_node_base *erase_node
)
{
    if (tree == NULL or erase_node == NULL or 
        ((__rb_tree_node *)erase_node)->color not_eq RB_TREE_NODE_COLOR_BLACK or
        not (erase_node->left and not (erase_node->right) 
            and ((__rb_tree_node *)erase_node->left)->color == RB_TREE_NODE_COLOR_RED or
        erase_node->right and not (erase_node->left) 
            and ((__rb_tree_node *)erase_node->right)->color == RB_TREE_NODE_COLOR_RED))
    {
        fprintf(stderr, "rb_tree_erase_case_black_node_with_red_son");
        exit(EXIT_FAILURE);
    }

    __tree_node_base *son = erase_node->left ? erase_node->left : erase_node->right;
    if (erase_node == (__tree_node_base *)(tree->__root)) 
    {
        son->parent = NULL;
        free(erase_node);
        tree->__root = (__rb_tree_node *)son;
        return (rb_tree_erase_result)
        {
            .parent_of_erase_node = NULL,
            .type_of_rebalancing = RB_TREE_TYPE_OF_REBALANCING_ERASE_BLACK_NODE_WITH_RED_SON
        };
    }
    else
    {
        rb_tree_erase_result erase_result = 
        {
            .parent_of_erase_node = (__rb_tree_node *)(erase_node->parent)
        };

        son->parent = erase_node->parent;
        if (erase_node->parent->left == erase_node) 
        {
            erase_node->parent->left = son;
            erase_result.ascending_child_side = RB_TREE_ASCENDING_CHILD_SIDE_LEFT;
        }
        else 
        {
            erase_node->parent->right = son;
            erase_result.ascending_child_side = RB_TREE_ASCENDING_CHILD_SIDE_RIGHT;
        }

        free(erase_node);
        erase_result.type_of_rebalancing = RB_TREE_TYPE_OF_REBALANCING_ERASE_BLACK_NODE_WITH_RED_SON;
        return erase_result;
    }
}

static rb_tree_erase_result
rb_tree_erase_case_one_children
(
    rb_tree *tree,
    __tree_node_base *erase_node
)
{
    if (tree == NULL or erase_node == NULL or 
        (erase_node->left and erase_node->right) or
        (erase_node->left == NULL and erase_node->right == NULL))
    {
        fprintf(stderr, "rb_tree_erase_case_one_children");
        exit(EXIT_FAILURE);
    }

    return rb_tree_erase_case_black_node_with_red_son(tree, erase_node);
}

static rb_tree_erase_result
rb_tree_erase_case_zero_children
(
    rb_tree *tree,
    __tree_node_base *erase_node
)
{
    if (tree == NULL or erase_node == NULL or erase_node->left or erase_node->right)
    {
        fprintf(stderr, "rb_tree_erase_case_zero_children");
        exit(EXIT_FAILURE);
    }

    if (((__rb_tree_node *)erase_node)->color == RB_TREE_NODE_COLOR_RED) {
        return rb_tree_erase_case_red_node_with_zero_children(tree, erase_node);
    }
    else {
        return rb_tree_erase_case_black_node_with_zero_children(tree, erase_node);
    }
}

static rb_tree_erase_result
rb_tree_erase_case_two_children
(
    rb_tree *tree,
    __tree_node_base *erase_node
)
{
    if (tree == NULL or erase_node == NULL or not (erase_node->left) or not (erase_node->right))
    {
        fprintf(stderr, "rb_tree_erase_case_two_children");
        exit(EXIT_FAILURE);
    }

    __tree_node_base *min_in_right_subtree = __tree_find_min_in_right_subtree(erase_node);
    erase_node->key = min_in_right_subtree->key;
    erase_node->value = min_in_right_subtree->value;

    if (min_in_right_subtree->right) {
        return rb_tree_erase_case_one_children(tree, min_in_right_subtree);
    }
    else {
        return rb_tree_erase_case_zero_children(tree, min_in_right_subtree);
    }
}

static void
rb_tree_rebalance_after_erase
(
    rb_tree *tree,
    rb_tree_erase_result erase_result
);

static void
rb_tree_rebalance_after_erase_black_brother_with_black_children
(
    rb_tree *tree,
    rb_tree_erase_result erase_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_rebalance_after_erase_black_brother_with_black_children");
        exit(EXIT_FAILURE);
    }

    __rb_tree_node *brother;
    if (erase_result.ascending_child_side == RB_TREE_ASCENDING_CHILD_SIDE_LEFT) {
        brother = (__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.right);
    }
    else {
        brother = (__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.left);
    }

    brother->color = RB_TREE_NODE_COLOR_RED;

    if (erase_result.parent_of_erase_node->color == RB_TREE_NODE_COLOR_RED) {
        erase_result.parent_of_erase_node->color = RB_TREE_NODE_COLOR_BLACK;
    }
    else
    {
        __tree_node_base *parent = &(erase_result.parent_of_erase_node->node_base);
        __tree_node_base *grandparent = parent->parent;
        if (grandparent)
        {
            erase_result = rb_tree_determine_rebalancing
            (
                (__rb_tree_node *)grandparent,
                grandparent->left == parent ? RB_TREE_ASCENDING_CHILD_SIDE_LEFT 
                    : RB_TREE_ASCENDING_CHILD_SIDE_RIGHT
            );
            rb_tree_rebalance_after_erase(tree, erase_result);
        }
    }
}

static void
rb_tree_rebalance_after_erase_red_brother_with_black_children
(
    rb_tree *tree,
    rb_tree_erase_result erase_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_rebalance_after_erase_black_brother_with_black_children");
        exit(EXIT_FAILURE);
    }

    __rb_tree_node *brother;
    if (erase_result.ascending_child_side == RB_TREE_ASCENDING_CHILD_SIDE_LEFT) 
    {
        brother = (__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.right);

        erase_result.parent_of_erase_node->color = RB_TREE_NODE_COLOR_RED;
        brother->color = RB_TREE_NODE_COLOR_BLACK;
        __tree_left_rotate((__tree_node_base *)(erase_result.parent_of_erase_node));
    }   
    else 
    {
        brother = (__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.left);

        erase_result.parent_of_erase_node->color = RB_TREE_NODE_COLOR_RED;
        brother->color = RB_TREE_NODE_COLOR_BLACK;
        __tree_right_rotate((__tree_node_base *)(erase_result.parent_of_erase_node));
    }

    if (erase_result.parent_of_erase_node == tree->__root) {
        tree->__root = brother;
    }

    erase_result = rb_tree_determine_rebalancing(
        erase_result.parent_of_erase_node, erase_result.ascending_child_side
    );
    rb_tree_rebalance_after_erase(tree, erase_result);
}

static void
rb_tree_rebalance_after_erase_black_brother_with_red_outer_son
(
    rb_tree *tree,
    rb_tree_erase_result erase_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_rebalance_after_erase_black_brother_with_red_outer_son");
        exit(EXIT_FAILURE);   
    }

    __rb_tree_node *brother, *red_son;
    if (erase_result.ascending_child_side == RB_TREE_ASCENDING_CHILD_SIDE_LEFT) 
    {
        brother = (__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.right);
        red_son = (__rb_tree_node *)(brother->node_base.right);     

        __tree_left_rotate((__tree_node_base *)((__tree_node_base *)(erase_result.parent_of_erase_node)));
    }
    else 
    {
        brother = (__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.left);
        red_son = (__rb_tree_node *)(brother->node_base.left);
        
        __tree_right_rotate((__tree_node_base *)((__tree_node_base *)(erase_result.parent_of_erase_node)));
    }

    if (erase_result.parent_of_erase_node == tree->__root) {
        tree->__root = brother;
    }

    red_son->color = RB_TREE_NODE_COLOR_BLACK;   
    brother->color = erase_result.parent_of_erase_node->color;
    erase_result.parent_of_erase_node->color = RB_TREE_NODE_COLOR_BLACK;
}

static void
rb_tree_rebalance_after_erase_black_brother_with_red_inner_son
(
    rb_tree *tree,
    rb_tree_erase_result erase_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_rebalance_after_erase_black_brother_with_red_inner_son");
        exit(EXIT_FAILURE);   
    }

    __rb_tree_node *brother, *red_son;
    if (erase_result.ascending_child_side == RB_TREE_ASCENDING_CHILD_SIDE_LEFT) 
    {
        brother = (__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.right);
        red_son = (__rb_tree_node *)(brother->node_base.left);

        __tree_right_rotate((__tree_node_base *)brother);
    }
    else 
    {
        brother = (__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.left);
        red_son = (__rb_tree_node *)(brother->node_base.right);
        
        __tree_left_rotate((__tree_node_base *)brother);
    }

    brother->color = RB_TREE_NODE_COLOR_RED;
    red_son->color = RB_TREE_NODE_COLOR_BLACK;
    rb_tree_rebalance_after_erase_black_brother_with_red_outer_son(tree, erase_result);
}

static void
rb_tree_rebalance_after_erase_black_node_with_red_son
(
    rb_tree *tree,
    rb_tree_erase_result erase_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_rebalance_after_erase_black_node_with_red_son");
        exit(EXIT_FAILURE);   
    }

    if (erase_result.parent_of_erase_node)
    {
        if (erase_result.ascending_child_side == RB_TREE_ASCENDING_CHILD_SIDE_LEFT) {
            ((__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.left))->color = RB_TREE_NODE_COLOR_BLACK;
        }
        else {
            ((__rb_tree_node *)(erase_result.parent_of_erase_node->node_base.right))->color = RB_TREE_NODE_COLOR_BLACK;
        }
    }
}   

static void
rb_tree_rebalance_after_erase
(
    rb_tree *tree,
    rb_tree_erase_result erase_result
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_rebalance_after_erase");
        exit(EXIT_FAILURE);
    }

    switch (erase_result.type_of_rebalancing)
    {
        case RB_TREE_TYPE_OF_REBALANCING_NOT_NEEDED:
            return;
        case RB_TREE_TYPE_OF_REBALANCING_RED_BROTHER_WITH_BLACK_CHILDREN:
            rb_tree_rebalance_after_erase_red_brother_with_black_children(tree, erase_result);
            break;
        case RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_BLACK_CHILDREN:
            rb_tree_rebalance_after_erase_black_brother_with_black_children(tree, erase_result);
            break;
        case RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_RED_INNER_SON:
            rb_tree_rebalance_after_erase_black_brother_with_red_inner_son(tree, erase_result);
            break;
        case RB_TREE_TYPE_OF_REBALANCING_BLACK_BROTHER_WITH_RED_OUTER_SON:
            rb_tree_rebalance_after_erase_black_brother_with_red_outer_son(tree, erase_result);
            break;
        case RB_TREE_TYPE_OF_REBALANCING_ERASE_BLACK_NODE_WITH_RED_SON:
            rb_tree_rebalance_after_erase_black_node_with_red_son(tree, erase_result);
            break;
    }

    if (tree->__root) {
        tree->__root->color = RB_TREE_NODE_COLOR_BLACK;
    }
}

void
rb_tree_erase
(
    rb_tree *tree,
    int key
)
{
    if (tree == NULL)
    {
        fprintf(stderr, "rb_tree_erase");
        exit(EXIT_FAILURE);
    }

    __tree_node_base *erase_node = __tree_find_or_parent((__tree_node_base *)(tree->__root), key);
    if (not (erase_node == NULL or erase_node->key not_eq key))
    {
        rb_tree_erase_result erase_result;
        if (erase_node->left and erase_node->right) {
            erase_result = rb_tree_erase_case_two_children(tree, erase_node);
        }
        else if (erase_node->left or erase_node->right) {
            erase_result = rb_tree_erase_case_one_children(tree, erase_node);
        }
        else {
            erase_result = rb_tree_erase_case_zero_children(tree, erase_node);
        }

        rb_tree_rebalance_after_erase(tree, erase_result);
        (tree->__size)--;
    }
}
