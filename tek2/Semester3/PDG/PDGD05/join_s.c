/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** join_s.c
*/

#include "string.h"

void join_s(string_t *this, char delim, const string_t *const *array)
{
    size_t array_size = 0;
    const char **c_array = NULL;
    size_t total_length = 0;

    if (!this || !array)
        return;
    for (const string_t *const *ptr = array; *ptr != NULL; ptr++) {
        total_length += strlen((*ptr)->str);
        array_size++;
    }
    if (array_size == 0)
        return;
    c_array = malloc((array_size + 1) * sizeof(*c_array));
    for (size_t i = 0; i < array_size; i++)
        c_array[i] = array[i]->str;
    c_array[array_size] = NULL;
    join_c(this, delim, c_array);
    free(c_array);
}
