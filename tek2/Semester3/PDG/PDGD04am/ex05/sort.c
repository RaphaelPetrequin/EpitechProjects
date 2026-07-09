/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04am-raphael.petrequin
** File description:
** sort.c
*/

#include <stdio.h>
#include <stdlib.h>

static int partition(int *arr, int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;
    int temp;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

static void quicksort(int *arr, int low, int high)
{
    int pivot_index;

    if (low < high) {
        pivot_index = partition(arr, low, high);
        quicksort(arr, low, pivot_index - 1);
        quicksort(arr, pivot_index + 1, high);
    }
}

void sort_int_array(int *array, size_t nmemb)
{
    quicksort(array, 0, nmemb - 1);
}

void sort_array(void *array, size_t nmemb, size_t size,
    int (*compar)(const void *, const void *))
{
    qsort(array, nmemb, size, compar);
}
