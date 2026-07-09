/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex04_0.c
*/

#include "list.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

unsigned int list_get_size(list_t *list)
{
    unsigned int size = 0;

    while (list) {
        size++;
        list = list->next;
    }
    return size;
}

bool list_is_empty(list_t *list)
{
    return list == NULL;
}

bool list_add_elem_at_front(list_t **front_ptr, void *elem)
{
    list_t *new_node = (list_t *)malloc(sizeof(list_t));

    if (!new_node)
        return false;
    new_node->value = elem;
    new_node->next = *front_ptr;
    *front_ptr = new_node;
    return true;
}

bool list_add_elem_at_back(list_t **front_ptr, void *elem)
{
    list_t *new_node = (list_t *)malloc(sizeof(list_t));
    list_t *current = NULL;

    if (!new_node)
        return false;
    new_node->value = elem;
    new_node->next = NULL;
    if (*front_ptr == NULL) {
        *front_ptr = new_node;
    } else {
        current = *front_ptr;
        while (current->next)
            current = current->next;
        current->next = new_node;
    }
    return true;
}

static bool parse_element(unsigned int pos, list_t **current,
    list_t **new_node)
{
    for (unsigned int i = 0; i < pos - 1; i++) {
        if (!(*current)) {
            free((*new_node));
            return false;
        }
        (*current) = (*current)->next;
    }
    return true;
}

bool list_add_elem_at_position(list_t **front_ptr, void *elem,
    unsigned int pos)
{
    list_t *new_node = NULL;
    list_t *current = NULL;

    if (pos == 0)
        return list_add_elem_at_front(front_ptr, elem);
    new_node = (list_t *)malloc(sizeof(list_t));
    if (!new_node)
        return false;
    new_node->value = elem;
    current = *front_ptr;
    if (!parse_element(pos, &current, &new_node))
        return false;
    if (!current) {
        free(new_node);
        return false;
    }
    new_node->next = current->next;
    current->next = new_node;
    return true;
}
