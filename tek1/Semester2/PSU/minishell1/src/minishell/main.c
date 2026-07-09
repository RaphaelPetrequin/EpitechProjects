/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** minishell1
*/

#include "../../include/minishell1.h"

char **make_copy_env(char **env)
{
    char **copy_env;
    int len = 0;

    for (; env[len] != NULL; len++);
    copy_env = malloc(sizeof(char *) * (len + 1));
    copy_env[len] = 0;
    for (int i = 0; env[i] != 0; i++)
        copy_env[i] = my_strdup(env[i]);
    return copy_env;
}

int main(int argc, char **argv, char **env)
{
    minishell_t ms;

    ms.old_cwd = NULL;
    if (argc != 1)
        return ITSFAIL;
    ms.env = make_copy_env(env);
    minishell1(&ms);
    free(ms.env);
    return ITSSUCCESS;
}
