/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex00.c
*/

#include "int_list.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

bool int_list_add_elem_at_back(int_list_t **front_ptr, int elem)
{
    int_list_t *new_node = malloc(sizeof(int_list_t));
    int_list_t *current = NULL;

    if (!new_node)
        return false;
    new_node->value = elem;
    new_node->next = NULL;
    if (*front_ptr == NULL) {
        *front_ptr = new_node;
    } else {
        current = *front_ptr;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    return true;
}

void int_list_dump(int_list_t *list)
{
    int_list_t *current = list;

    while (current != NULL) {
        printf("%d\n", current->value);
        current = current->next;
    }
}

unsigned int int_list_get_size(int_list_t *list)
{
    unsigned int size = 0;
    int_list_t *current = list;

    while (current != NULL) {
        size++;
        current = current->next;
    }
    return size;
}

bool int_list_is_empty(int_list_t *list)
{
    return (list == NULL);
}

void int_list_clear(int_list_t **front_ptr)
{
    int_list_t *current = *front_ptr;
    int_list_t *next = NULL;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    *front_ptr = NULL;
}
