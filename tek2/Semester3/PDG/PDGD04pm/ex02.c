/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex02.c
*/

#include "int_list.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

int int_list_get_elem_at_front(int_list_t *list)
{
    if (list == NULL)
        return 0;
    return list->value;
}

int int_list_get_elem_at_back(int_list_t *list)
{
    if (list == NULL)
        return 0;
    while (list->next != NULL)
        list = list->next;
    return list->value;
}

int int_list_get_elem_at_position(int_list_t *list, unsigned int position)
{
    unsigned int index = 0;

    if (list == NULL)
        return 0;
    while (list != NULL) {
        if (index == position)
            return list->value;
        list = list->next;
        index++;
    }
    return 0;
}

void print_list(int_list_t *list)
{
    while (list != NULL) {
        printf("%d -> ", list->value);
        list = list->next;
    }
    printf("NULL\n");
}
