/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex07_0.c
*/

#include "list.h"
#include "map.h"
#include <stdlib.h>

unsigned int map_get_size(map_t *map)
{
    return list_get_size(map);
}

bool map_is_empty(map_t *map)
{
    return list_is_empty(map);
}

static bool change_value(int cmp_result, pair_t **pair, void *value)
{
    if (cmp_result == 0) {
        (*pair)->value = value;
        return true;
    }
    return false;
}

bool map_add_elem(map_t **map_ptr, void *key, void *value,
    key_comparator_t key_cmp)
{
    pair_t *new_pair = NULL;
    pair_t *pair = NULL;

    for (list_t *current = *map_ptr; current; current = current->next) {
        pair = (pair_t *)current->value;
        if (change_value(key_cmp(key, pair->key), &pair, value))
            return true;
    }
    new_pair = malloc(sizeof(pair_t));
    if (!new_pair)
        return false;
    new_pair->key = key;
    new_pair->value = value;
    return list_add_elem_at_back(map_ptr, new_pair);
}

void *map_get_elem(map_t *map, void *key, key_comparator_t key_cmp)
{
    list_t *current = map;
    pair_t *pair = NULL;

    for (; current; current = current->next) {
        pair = (pair_t *)current->value;
        if (key_cmp(key, pair->key) == 0)
            return pair->value;
    }
    return NULL;
}

static void move_elem(list_t **prev, list_t **current, map_t **map_ptr)
{
    if (*prev) {
        (*prev)->next = (*current)->next;
    } else {
        *map_ptr = (*current)->next;
    }
}

bool map_del_elem(map_t **map_ptr, void *key, key_comparator_t key_cmp)
{
    list_t *prev = NULL;
    list_t *current = *map_ptr;
    pair_t *pair = NULL;

    for (; current; current = current->next) {
        pair = (pair_t *)current->value;
        if (key_cmp(key, pair->key) == 0) {
            move_elem(&prev, &current, map_ptr);
            free(pair);
            free(current);
            return true;
        }
        prev = current;
    }
    return false;
}
