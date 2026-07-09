/*
** EPITECH PROJECT, 2023
** my_putstr
** File description:
** day04 - task02
*/

#include "include/my.h"

int my_putstr(char const *str)
{
    write(1, str, my_strlen(str));
    return (0);
}
