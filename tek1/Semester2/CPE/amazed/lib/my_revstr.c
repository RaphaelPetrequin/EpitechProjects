/*
** EPITECH PROJECT, 2023
** my_revstr
** File description:
** day06 - task03
*/

#include "include/my.h"

void charswap(char *a, char *b)
{
    char c = *a;

    *a = *b;
    *b = c;
}

char *my_revstr(char *str)
{
    int i = my_strlen(str) - 1;
    int c = 0;

    for (i; i >= c; i--) {
        charswap(&str[c], &str[i]);
        c++;
    }
    return (str);
}
