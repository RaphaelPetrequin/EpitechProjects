/*
** EPITECH PROJECT, 2024
** MY_PUTSTR
** File description:
** displays str
*/

#include "../../include/minishell1.h"

int my_putstr(char const *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        my_putchar(str[i]);
    return (0);
}
