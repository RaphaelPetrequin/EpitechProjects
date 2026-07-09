/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_unsetenv
*/

#include "../../include/minishell1.h"

char **create_allvars(char **command)
{
    char **all_var = malloc(sizeof(char *) * (my_str2len(command) + 1));

    for (int i = 1; command[i] != NULL; i++) {
        all_var[i] = malloc(sizeof(char) * (my_strlen(command[i]) + 2));
        all_var[i] = my_strcpy(all_var[i], command[i]);
        all_var[i] = my_strcat(all_var[i], "=\0");
    }
    all_var[my_str2len(command)] = 0;
    return all_var;
}

int search_var(char **env, char **command, char **env_copy, int i)
{
    for (int j = 1; command[j] != NULL; j++) {
        if (my_strncmp(env[i], command[j], my_strlen(command[j])) == 0)
            return ITSSUCCESS;
    }
    return PASS;
}

char **supp_data(char **env_copy, char **env, int i)
{
    int index = 0;

    for (; env[i + index] != NULL; index++)
        env_copy[i] = env_copy[i + index];
    env_copy[i + index - 1] = 0;
    return env_copy;
}

char **supp_var(char **env, int env_len, char **command)
{
    char **env_copy = malloc(sizeof(char *) * env_len);

    for (int i = 0; env[i] != NULL; i++)
        env_copy[i] = my_strdup(env[i]);
    for (int i = 0; env[i] != NULL; i++)
        if (search_var(env, command, env_copy, i) == ITSSUCCESS) {
            env_copy = supp_data(env_copy, env, i);
            return env_copy;
        }
    env_copy[env_len] = 0;
    return env_copy;
}

int make_unsetenv(char **command, minishell_t *ms)
{
    char **all_vars = create_allvars(command);
    char **env_copy = NULL;
    int env_len = 0;

    if (command[1] == NULL)
        mini_printf("unsetenv: Too few arguments.\n");
    env_len = my_str2len(ms->env);
    env_copy = supp_var(ms->env, env_len, all_vars);
    ms->env = env_copy;
    return ITSSUCCESS;
}
