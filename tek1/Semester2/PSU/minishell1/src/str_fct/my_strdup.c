/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-bsminishell1-raphael.petrequin
** File description:
** my_strdup
*/

#include "../../include/minishell1.h"

char *my_strdup(char const *src)
{
    char *str;
    int i = 0;
    int len_src = my_strlen(src);

    str = malloc(sizeof(char) * (len_src + 1));
    if (str == NULL)
        return NULL;
    str = my_strcpy(str, src);
    return (str);
}
