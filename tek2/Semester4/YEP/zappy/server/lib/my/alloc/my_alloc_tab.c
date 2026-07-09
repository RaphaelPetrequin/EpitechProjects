/*
** EPITECH PROJECT, 2023
** B-PSU-200-STG-2-1-minishell2-titouan.pradoura
** File description:
** my_alloc_tab.c
*/

#include "my.h"


/*@brief;
* Allocates memory for an array of strings (tab) of a given size.
* Initializes all pointers in the array to NULL.
*
* @param size The number of strings in the array.
* @return A pointer to the allocated array, or NULL if allocation fails.
*/
char **my_alloc_tab(int size)
{
    char **temp = my_malloc(sizeof(char *) * (long unsigned int)(size + 1));

    for (int i = 0; i <= size; i++)
        temp[i] = NULL;
    return temp;
}
