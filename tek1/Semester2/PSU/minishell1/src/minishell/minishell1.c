/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** minishell1
*/

#include "../../include/minishell1.h"

static char **init_command(char **command, char *input)
{
    int i = 0;
    int len = 0;
    char *copy = my_strdup(input);
    char *token = strtok(copy, " ");

    for (; token != NULL; len++)
        token = strtok(NULL, " ");
    command = malloc(sizeof(char *) * (len + 1));
    command[len] = NULL;
    token = strtok(input, " ");
    for (; token != NULL; i++) {
        command[i] = token;
        token = strtok(NULL, " ");
    }
    free(copy);
    return command;
}

static void free_command_and_input(char **command, char *input)
{
    free(input);
    free(command);
}

static int execute(char **command, minishell_t *ms)
{
    int nb_paths = 0;
    char *bin = command[0];
    char *link_path = search_path(ms->env, "PATH=");
    char **paths = get_paths(link_path, bin, &nb_paths);

    if (command_known(command[0]) == ITSSUCCESS)
        return execute_command(command, ms);
    if (execute_bin(command, ms->env, paths, nb_paths) == ITSSUCCESS)
        return ITSSUCCESS;
    return ITSERROR;
}

int minishell1(minishell_t *ms)
{
    char *input = NULL;
    char **command = NULL;
    size_t len = 0;
    ssize_t read;

    while (1) {
        my_putstr(PROMPT);
        if (getline(&input, &len, stdin) == EOF) {
            my_putstr("exit\n");
            break;
        }
        input = my_cleanstr(input);
        if (input[0] == '\0')
            continue;
        command = init_command(command, input);
        if (execute(command, ms) == ITSSUCCESS)
            continue;
    }
    free_command_and_input(command, input);
    return ITSSUCCESS;
}
