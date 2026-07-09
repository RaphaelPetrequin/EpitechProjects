/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_strcat
*/

#include "../../include/minishell1.h"

char *my_strcat(char *dest, char const *src)
{
    char *ptr = dest;

    for (; *ptr != '\0'; ptr++);
    my_strcpy(ptr, src);
    return (dest);
}
