#ifndef __AVL_TREE_H__
#define __AVL_TREE_H__

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct __avl_tree_node __avl_tree_node;
struct __avl_tree_node
{
    __avl_tree_node *parent;
    __avl_tree_node *left;
    __avl_tree_node *right;
    int key;
    int value;
    int8_t balance : 2;
};

typedef struct __avl_tree_sentinel
{
    __avl_tree_node *root;
    __avl_tree_node *left;
    __avl_tree_node *right;
} __avl_tree_sentinel;

typedef struct avl_tree 
{
    __avl_tree_sentinel __sentinel;
    size_t __size;
} avl_tree;

typedef struct avl_tree_iterator
{
    avl_tree *__tree;
    void *__node;
} avl_tree_iterator;

bool
avl_tree_iterator_equal
(
    avl_tree_iterator lhs,
    avl_tree_iterator rhs
);

__avl_tree_node *
__left_rotate
(
    __avl_tree_node *rotatable_node
);

__avl_tree_node *
__right_rotate
(
    __avl_tree_node *rotatable_node
);

avl_tree 
avl_tree_create(void);

typedef enum avl_tree_get_iterator_result : uint8_t
{
    AVL_TREE_GET_ITERATOR_RESULT_SUCCESS, // Итератор успешно получен
    AVL_TREE_GET_ITERATOR_RESULT_FALSE    // Итератор находится в невалидном состоянии (в функцию был передан NULL-указатель)
} avl_tree_get_iterator_result;

avl_tree_iterator
avl_tree_begin
(
    avl_tree *tree,
    avl_tree_get_iterator_result *result
);

avl_tree_iterator
avl_tree_last
(
    avl_tree *tree,
    avl_tree_get_iterator_result *result
);

avl_tree_iterator
avl_tree_end
(
    avl_tree *tree,
    avl_tree_get_iterator_result *result
);

typedef enum avl_tree_find_result : uint8_t 
{ 
    AVL_TREE_FIND_RESULT_SUCCESS, // Итератор указывает на найденный элемент (либо находится в end-состоянии)
    AVL_TREE_FIND_RESULT_FAIL     // Поиск не удался (tree == NULL). Итератор в невалидном состоянии
} avl_tree_find_result;

__avl_tree_node *
__avl_tree_find
(
    avl_tree *tree,
    int key
);

avl_tree_iterator
avl_tree_find
(
    avl_tree *tree,
    int key,
    avl_tree_find_result *result
);

typedef enum avl_tree_insert_result : uint8_t 
{ 
    AVL_TREE_INSERT_RESULT_SUCCESS, // Итератор указывает на вставленный элемент 
    AVL_TREE_INSERT_RESULT_EXISTS,  // Ключ уже существовал в дереве. Итератор указывает на существующий элемент
    AVL_TREE_INSERT_RESULT_FAIL     // Вставка не удалась (tree == NULL). Итератор в невалидном состоянии
} avl_tree_insert_result;

avl_tree_iterator
avl_tree_insert
(
    avl_tree *tree,
    int key,
    int value,
    avl_tree_insert_result *result
);

#endif // __AVL_TREE_H__
