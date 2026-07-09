/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex03.c
*/

#include "int_list.h"
#include <stdlib.h>
#include <stdbool.h>

bool int_list_del_elem_at_front(int_list_t **front_ptr)
{
    int_list_t *to_delete = NULL;

    if (*front_ptr == NULL)
        return false;
    to_delete = *front_ptr;
    *front_ptr = (*front_ptr)->next;
    free(to_delete);
    return true;
}

bool int_list_del_elem_at_back(int_list_t **front_ptr)
{
    int_list_t *current = NULL;

    if (*front_ptr == NULL)
        return false;
    current = *front_ptr;
    if (current->next == NULL) {
        free(current);
        *front_ptr = NULL;
        return true;
    }
    while (current->next->next != NULL)
        current = current->next;
    free(current->next);
    current->next = NULL;
    return true;
}

bool int_list_del_elem_at_position(int_list_t **front_ptr,
    unsigned int position)
{
    int_list_t *current = NULL;
    int_list_t *to_delete = NULL;
    unsigned int index = 0;

    if (*front_ptr == NULL)
        return false;
    if (position == 0)
        return int_list_del_elem_at_front(front_ptr);
    current = *front_ptr;
    while (current != NULL && index < position - 1) {
        current = current->next;
        index++;
    }
    if (current == NULL || current->next == NULL)
        return false;
    to_delete = current->next;
    current->next = to_delete->next;
    free(to_delete);
    return true;
}
