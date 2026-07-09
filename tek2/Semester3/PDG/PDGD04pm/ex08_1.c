/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex08_1.c
*/

#include "tree.h"
#include "stack.h"
#include "queue.h"
#include "list.h"
#include <stdlib.h>

static bool is_visited(tree_t *node, list_t *visited)
{
    while (visited != NULL) {
        if (visited->value == node)
            return true;
        visited = visited->next;
    }
    return false;
}

static bool add_to_visited(tree_t *node, list_t **visited)
{
    return list_add_elem_at_back(visited, node);
}

static void process_children(tree_t *current, container_t *container,
    list_t **visited)
{
    list_t *curr_child = current->children;
    tree_t *child_node = NULL;

    while (curr_child != NULL) {
        child_node = (tree_t *)curr_child->value;
        if (is_visited(child_node, *visited))
            continue;
        if (!add_to_visited(child_node, visited))
            return;
        container->push_func(container->container, child_node);
        curr_child = curr_child->next;
    }
}

void tree_traversal(tree_t *tree, container_t *container,
    dump_func_t dump_func)
{
    list_t *visited = NULL;
    tree_t *current = NULL;

    if (tree == NULL || container == NULL || container->push_func == NULL
    || container->pop_func == NULL)
        return;
    container->push_func(container->container, tree);
    add_to_visited(tree, &visited);
    while (true) {
        current = container->pop_func(container->container);
        if (current == NULL)
            break;
        dump_func(current->data);
        process_children(current, container, &visited);
    }
    list_clear(&visited);
}
