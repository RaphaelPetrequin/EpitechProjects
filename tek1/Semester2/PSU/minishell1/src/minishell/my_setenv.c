/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_setenv
*/

#include "../../include/minishell1.h"

char *create_fullvar(char **command)
{
    char *var = my_strdup(command[1]);
    char *val = (command[2] == NULL) ? my_strdup("\0") : my_strdup(command[2]);
    int len = my_strlen(var) + my_strlen(val);
    char *full_var = malloc(sizeof(char) * (len + 2));

    full_var = my_strcpy(full_var, var);
    full_var = my_strcat(full_var, "=");
    full_var = my_strcat(full_var, val);
    full_var[len + 1] = 0;
    return full_var;
}

int already_exist(char **env, char *var, int *index)
{
    int var_len = my_strlen(var);

    for (; *env != 0; env++) {
        (*index)++;
        if (my_strncmp(*env, var, var_len) == 0)
            return *index;
    }
    return -1;
}

char **create_envcopy(char **env, int env_len, char **command)
{
    char **env_copy = malloc(sizeof(char *) * (env_len + 2));
    char *full_var = create_fullvar(command);
    int index = 0;

    for (int i = 0; env[i] != NULL; i++)
        env_copy[i] = my_strdup(env[i]);
    if (already_exist(env, full_var, &index) >= 0)
        env_copy[index - 1] = my_strdup(full_var);
    else {
        env_copy[env_len] = my_strdup(full_var);
        env_copy[env_len + 1] = 0;
    }
    return env_copy;
}

int test_args(char *command)
{
    int i = 1;

    if ((my_isalpha(command[0]) != 1) && command[0] != '_') {
        mini_printf("setenv: Variable name must begin with a letter.\n");
        return PASS;
    }
    for (; my_isalphanum(command[i]) == 1 || command[i] == '_'; i++);
    if (i != my_strlen(command)) {
        mini_printf(\
        "setenv: Variable name must contain alphanumeric characters.\n");
        return PASS;
    }
    return ITSSUCCESS;
}

int make_setenv(char **command, minishell_t *ms)
{
    char **env_copy = NULL;
    int env_len = 0;

    if (command[1] == NULL)
        return make_env(command, ms->env);
    if (my_str2len(command) > 3) {
        mini_printf("setenv: Too many arguments.\n");
        return PASS;
    }
    if (test_args(command[1]) == PASS)
        return PASS;
    env_len = my_str2len(ms->env);
    env_copy = create_envcopy(ms->env, env_len, command);
    ms->env = env_copy;
    return ITSSUCCESS;
}
