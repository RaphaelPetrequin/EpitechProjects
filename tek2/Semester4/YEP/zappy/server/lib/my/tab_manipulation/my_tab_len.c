/*
** EPITECH PROJECT, 2023
** B-PSU-200-STG-2-1-minishell2-titouan.pradoura
** File description:
** my_tab_len.c
*/

#include "my.h"


/**
 * @brief
 * Calculates the length of a string array (tab).
 *
 * This function counts the number of non-NULL strings in the provided
 * array of strings (tab). It returns the count of strings until it
 * encounters a NULL pointer.
 *
 * @param tab The array of strings to count.
 * @return The number of non-NULL strings in the array.
 */
int my_tab_len(char **tab)
{
    int len = 0;

    if (tab == NULL)
        return 0;
    for (len = 0; tab && tab[len]; len++);
    return len;
}
