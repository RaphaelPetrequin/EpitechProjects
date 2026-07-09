/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_env
*/

#include "../../include/minishell1.h"

int make_env(char **command, char **env)
{
    for (int i = 0; command[i] != NULL; i++)
        if (i != 0)
            return ITSERROR;
    for (int i = 0; env[i] != NULL; i++)
        mini_printf("%s\n", env[i]);
    return ITSSUCCESS;
}
