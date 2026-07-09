/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex01.c
*/

#include "int_list.h"
#include <stdio.h>
#include <stdlib.h>

bool int_list_add_elem_at_front(int_list_t **front_ptr, int elem)
{
    int_list_t *new_node = (int_list_t *)malloc(sizeof(int_list_t));

    if (new_node == NULL)
        return false;
    new_node->value = elem;
    new_node->next = *front_ptr;
    *front_ptr = new_node;
    return true;
}

bool int_list_add_elem_at_position(int_list_t **front_ptr, int elem,
    unsigned int position)
{
    int_list_t *current = NULL;
    int_list_t *new_node = NULL;
    unsigned int index = 0;

    if (position == 0)
        return int_list_add_elem_at_front(front_ptr, elem);
    current = *front_ptr;
    while (current != NULL && index < position - 1) {
        current = current->next;
        index++;
    }
    if (current == NULL)
        return false;
    new_node = (int_list_t *)malloc(sizeof(int_list_t));
    if (new_node == NULL)
        return false;
    new_node->value = elem;
    new_node->next = current->next;
    current->next = new_node;
    return true;
}
