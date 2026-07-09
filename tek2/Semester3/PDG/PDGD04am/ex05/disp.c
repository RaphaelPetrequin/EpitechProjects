/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04am-raphael.petrequin
** File description:
** disp.c
*/

#include <stdio.h>
#include <stddef.h>

void disp_int_array(const int *array, size_t nmemb)
{
    for (size_t i = 0; i < nmemb; i++)
        printf("%d\n", array[i]);
}

void disp_array(const void *array, size_t nmemb, size_t size,
    void (*print)(const void *))
{
    const char *arr;
    const void *current_elem;

    if (array == NULL || print == NULL || nmemb == 0)
        return;
    arr = (const char *)array;
    for (size_t i = 0; i < nmemb; i++) {
        current_elem = arr + (i * size);
        print(current_elem);
    }
}
