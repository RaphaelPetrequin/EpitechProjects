/*
** EPITECH PROJECT, 2023
** B-CPE-200-STG-2-1-amazed-titouan.pradoura
** File description:
** my_free_tab.c
*/

#include "my.h"

static void free_tab_no_size(char **tab)
{
    if (!tab)
        return;
    for (int i = 0; tab[i] != NULL; i++) {
        my_free(tab[i]);
    }
    my_free(tab);
}

/*@brief
* Frees a dynamically allocated array of strings (tab).
* It iterates through each string in the array, frees it,
* and then frees the array itself.
*
* @param tab The array of strings to free.
* @param tab_size The size of the array.
* If -1, it will free until the first NULL.
*/
void my_free_tab(char **tab, int tab_size)
{
    if (!tab)
        return;
    if (tab_size == -1) {
        free_tab_no_size(tab);
        return;
    }
    for (int i = 0; i < tab_size; i++) {
        my_free(tab[i]);
    }
    my_free(tab);
}
