/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04am-raphael.petrequin
** File description:
** uniq.c
*/

#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

int is_duplicate(size_t i, int *array, size_t unique_count)
{
    for (size_t j = 0; j < unique_count; j++) {
        if (array[i] == array[j])
            return 1;
    }
    return 0;
}

size_t uniq_int_array(int *array, size_t nmemb)
{
    size_t unique_count = 0;

    for (size_t i = 0; i < nmemb; i++) {
        if (!is_duplicate(i, array, unique_count)) {
            array[unique_count] = array[i];
            unique_count++;
        }
    }
    return unique_count;
}

size_t uniq_array(void *array, size_t nmemb, size_t size,
    int (*compar)(const void *, const void *))
{
    size_t new_size = 1;
    char *current = NULL;
    char *prev = NULL;
    int is_duplicate = 0;

    for (size_t i = 1; i < nmemb; i++) {
        current = (char *)array + (i * size);
        prev = (char *)array + ((new_size - 1) * size);
        is_duplicate = 0;
        for (size_t j = 0; j < new_size && is_duplicate == 0; j++) {
            prev = (char *)array + (j * size);
            is_duplicate = (compar(current, prev) == 0) ? 1 : is_duplicate;
        }
        if (!is_duplicate) {
            memcpy((char *)array + (new_size * size), current, size);
            new_size++;
        }
    }
    return new_size;
}
