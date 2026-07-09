/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex04_1.c
*/

#include "list.h"
#include <stdio.h>
#include <stdlib.h>

void *list_get_elem_at_front(list_t *list)
{
    return list ? list->value : NULL;
}

void *list_get_elem_at_back(list_t *list)
{
    if (!list)
        return NULL;
    while (list->next)
        list = list->next;
    return list->value;
}

void *list_get_elem_at_position(list_t *list, unsigned int position)
{
    for (unsigned int i = 0; i < position && list; i++)
        list = list->next;
    return list ? list->value : NULL;
}

bool list_del_elem_at_front(list_t **front_ptr)
{
    list_t *to_delete = NULL;

    if (!*front_ptr)
        return false;
    to_delete = *front_ptr;
    *front_ptr = (*front_ptr)->next;
    to_delete->next = NULL;
    free(to_delete);
    return true;
}

bool list_del_elem_at_back(list_t **front_ptr)
{
    list_t *current = NULL;

    if (!*front_ptr)
        return false;
    current = *front_ptr;
    if (!current->next) {
        free(current);
        *front_ptr = NULL;
        return true;
    }
    while (current->next->next)
        current = current->next;
    free(current->next);
    current->next = NULL;
    return true;
}
