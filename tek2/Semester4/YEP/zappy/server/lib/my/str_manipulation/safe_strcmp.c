/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** safe_strcmp
*/

#include "my.h"
#include <string.h>
#include <stdio.h>

int safe_strcmp(const char *str1, const char *str2)
{
    if (str1 == NULL || str2 == NULL) {
        if (str1 == NULL && str2 == NULL)
            return 0;
        return (str1 == NULL) ? -1 : 1;
    }
    return strcmp(str1, str2);
}
