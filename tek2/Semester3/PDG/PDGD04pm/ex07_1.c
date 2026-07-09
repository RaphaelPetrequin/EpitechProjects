/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex07_1.c
*/

#include "list.h"
#include "map.h"
#include <stdlib.h>

void map_clear(map_t **map_ptr)
{
    pair_t *curr;

    for (list_t *list = *map_ptr; list; list = list->next) {
        curr = (pair_t *) list->value;
        free(curr);
    }
    list_clear(map_ptr);
}
