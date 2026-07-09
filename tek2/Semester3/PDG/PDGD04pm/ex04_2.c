/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex04_2.c
*/

#include "list.h"
#include <stdio.h>
#include <stdlib.h>

bool list_del_elem_at_position(list_t **front_ptr, unsigned int position)
{
    list_t *current = NULL;
    list_t *to_delete = NULL;

    if (!*front_ptr)
        return false;
    if (position == 0)
        return list_del_elem_at_front(front_ptr);
    current = *front_ptr;
    for (unsigned int i = 0; i < position - 1 && current; i++)
        current = current->next;
    if (!current || !current->next)
        return false;
    to_delete = current->next;
    current->next = to_delete->next;
    free(to_delete);
    return true;
}

void list_clear(list_t **front_ptr)
{
    list_t *current = *front_ptr;
    list_t *next_node = NULL;

    while (current) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
    *front_ptr = NULL;
}

void list_dump(list_t *list, value_displayer_t val_disp)
{
    while (list) {
        val_disp(list->value);
        list = list->next;
    }
}
