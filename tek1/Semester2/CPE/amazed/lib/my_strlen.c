/*
** EPITECH PROJECT, 2023
** my_putstr
** File description:
** day04 - task02
*/

#include "include/my.h"

int my_strlen(char const *str)
{
    int i = 0;

    while (str[i] != '\0')
        i++;
    return (i);
}
