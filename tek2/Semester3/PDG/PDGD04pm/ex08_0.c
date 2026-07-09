/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex08_0.c
*/

#include "tree.h"
#include "stack.h"
#include "queue.h"
#include "list.h"
#include <stdlib.h>

bool tree_is_empty(tree_t *tree)
{
    return (tree == NULL || tree->children == NULL
    || list_is_empty(tree->children));
}

void tree_node_dump(tree_t *node, dump_func_t dump_func)
{
    if (node == NULL || dump_func == NULL)
        return;
    dump_func(node->data);
}

bool init_tree(tree_t **tree_ptr, void *data)
{
    if (tree_ptr == NULL || data == NULL)
        return false;
    *tree_ptr = (tree_t *)malloc(sizeof(tree_t));
    if (*tree_ptr == NULL)
        return false;
    (*tree_ptr)->data = data;
    (*tree_ptr)->children = NULL;
    return true;
}

tree_t *tree_add_child(tree_t *node, void *data)
{
    tree_t *child = NULL;

    if (node == NULL || data == NULL)
        return NULL;
    child = (tree_t *)malloc(sizeof(tree_t));
    if (child == NULL)
        return NULL;
    child->data = data;
    child->children = NULL;
    if (node->children == NULL)
        node->children = NULL;
    if (!list_add_elem_at_back(&(node->children), child)) {
        free(child);
        return NULL;
    }
    return child;
}

static bool loop_tree(list_t **current, tree_t **child)
{
    for (; *current != NULL; *current = (*current)->next) {
        *child = (tree_t *)(*current)->value;
        if (!tree_destroy(child))
            return false;
    }
    return true;
}

bool tree_destroy(tree_t **tree_ptr)
{
    tree_t *tree;
    list_t *child;

    if (!tree_ptr || !(*tree_ptr))
        return false;
    tree = *tree_ptr;
    child = tree->children;
    while (child) {
        tree_destroy((tree_t **)&child->value);
        child = child->next;
    }
    list_clear(&tree->children);
    free(tree);
    *tree_ptr = NULL;
    return true;
}
