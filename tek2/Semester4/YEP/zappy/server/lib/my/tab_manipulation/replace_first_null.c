/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** replace_first_null
*/

#include "my.h"

/*@brief
* Replaces the first NULL pointer in a string array with a new string.
* If the array is NULL or the string is NULL, it does nothing.
*
* @param tab The array of strings where the first NULL will be replaced.
* @param str The string to insert into the first NULL position.
*/
void replace_first_null(char **tab, const char *str, size_t tab_size)
{
    if (!tab || !str)
        return;
    for (size_t i = 0; i < tab_size; i++) {
        if (tab[i] == NULL) {
            tab[i] = strdup(str);
            return;
        }
    }
}
