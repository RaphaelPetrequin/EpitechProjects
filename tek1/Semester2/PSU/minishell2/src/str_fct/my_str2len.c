/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_str2len
*/

#include <stdio.h>

int my_str2len(char **env)
{
    int i = 0;

    for (; env[i] != NULL; i++);
    return i;
}
