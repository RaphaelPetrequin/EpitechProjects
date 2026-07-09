/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04am-raphael.petrequin
** File description:
** array_1d_to_2d.c
*/

#include <stdio.h>
#include <stdlib.h>

void array_1d_to_2d(const int *array, size_t height, size_t width, int ***res)
{
    int array_index = 0;

    *res = malloc(sizeof(int *) * height);
    for (int i = 0; i < height; i++)
        (*res)[i] = malloc(sizeof(int) * width);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            (*res)[i][j] = array[array_index];
            array_index++;
        }
    }
}

void array_2d_free(int **array, size_t height, size_t width)
{
    for (int i = 0; i < height; i++)
        free(array[i]);
    free(array);
}
