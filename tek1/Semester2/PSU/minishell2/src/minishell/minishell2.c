/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** minishell2
*/

#include "minishell2.h"

static int my_exit(void)
{
    my_putstr("exit\n");
    return 0;
}

int execute(minishell_t *ms, command_t *st_command)
{
    int nb_paths = 0;
    char **command = st_command->command;
    char *bin = command[0];
    char *link_path = search_path(ms->env, "PATH=");
    char **paths = get_paths(link_path, bin, &nb_paths);

    if (command_known(command[0]) == ITSSUCCESS)
        return execute_command(command, ms);
    if (execute_bin(ms, command, paths, nb_paths) == ITSSUCCESS)
        return ITSSUCCESS;
    return ITSERROR;
}

static int is_simple_bin(char *operator)
{
    if (my_strcmp(operator, " ") == 0)
        return ITSSUCCESS;
    return PASS;
}

static int run_commands(minishell_t *ms)
{
    command_t *command = ms->command;

    while (command != NULL) {
        if (is_redirection_output(command->operator) == ITSSUCCESS)
            execute_redirection_output(command, ms, command->operator);
        if (is_redirection_input(command->operator) == ITSSUCCESS)
            execute_redirection_input(command, ms, command->operator);
        if (is_pipe(command->operator) == ITSSUCCESS)
            execute_pipe(command, ms);
        if (is_simple_bin(command->operator) == ITSSUCCESS)
            execute(ms, command);
        command = command->next;
    }
    while (ms->command != NULL) {
        free(ms->command->command);
        free(ms->command->operator);
        ms->command = ms->command->next;
    }
    return ITSSUCCESS;
}

int minishell2(minishell_t *ms)
{
    char *input = NULL;
    size_t len = 0;
    ssize_t read;

    while (1) {
        my_putstr(PROMPT);
        if (getline(&input, &len, stdin) == EOF)
            return my_exit();
        input = my_cleanstr(input);
        if (input[0] == '\0')
            continue;
        ms->command = malloc(sizeof(command_t));
        ms->command->command = NULL;
        ms->command->next = NULL;
        ms->command = parse_input(ms->command, input);
        if (run_commands(ms) == ITSSUCCESS)
            continue;
    }
    return ITSSUCCESS;
}
