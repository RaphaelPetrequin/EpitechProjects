/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** join_c.c
*/

#include "string.h"

static size_t make_join(size_t array_size, char *result, char delim,
    const char *const *array)
{
    size_t offset = 0;

    for (size_t i = 0; i < array_size; i++) {
        memcpy(result + offset, array[i], strlen(array[i]));
        offset += strlen(array[i]);
        if (i < array_size - 1) {
            result[offset] = delim;
            offset++;
        }
    }
    return offset;
}

void join_c(string_t *this, char delim, const char *const *array)
{
    size_t array_size = 0;
    size_t total_length = 0;
    size_t offset = 0;
    char *result;

    if (!this || !array)
        return;
    for (const char *const *ptr = array; *ptr != NULL; ptr++) {
        total_length += strlen(*ptr);
        array_size++;
    }
    if (array_size > 0)
        total_length += (array_size - 1);
    result = malloc(total_length + 1);
    offset = make_join(array_size, result, delim, array);
    result[offset] = '\0';
    free(this->str);
    this->str = result;
}
