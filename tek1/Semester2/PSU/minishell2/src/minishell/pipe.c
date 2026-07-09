/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell2-raphael.petrequin
** File description:
** pipe
*/

#include "minishell2.h"

int is_pipe(char *operator)
{
    if (my_strcmp(operator, "|") == 0)
        return ITSSUCCESS;
    return PASS;
}

char **parse_pipe(char **command, char *input)
{
    int i = 0;
    int len = 0;
    char *copy = my_strdup(input);
    char *token = strtok(copy, "|");

    for (; token != NULL; len++)
        token = strtok(NULL, "|");
    command = malloc(sizeof(char *) * (len + 1));
    command[len] = NULL;
    token = strtok(input, "|");
    for (; token != NULL; i++) {
        command[i] = token;
        token = strtok(NULL, "|");
    }
    free(copy);
    return command;
}

int exec_second_command(int *fd, command_t *command, minishell_t *ms)
{
    close(fd[0]);
    dup2(fd[1], STDOUT_FILENO);
    close(fd[1]);
    execute(ms, command);
    exit(ITSSUCCESS);
}

int exec_first_command(int *fd, int original_fd, command_t *command,
    minishell_t *ms)
{
    close(fd[1]);
    dup2(fd[0], STDIN_FILENO);
    close(fd[0]);
    execute(ms, command);
    dup2(original_fd, STDIN_FILENO);
}

int execute_pipe(command_t *command, minishell_t *ms)
{
    char *bin = command->command[0];
    char **arguments = parse_pipe(arguments, bin);
    int original_fd = dup(STDIN_FILENO);
    pid_t pid;
    int fd[2];

    arguments[1] = my_cleanstr(arguments[1]);
    pipe(fd);
    pid = fork();
    if (pid == 0) {
        command->command = init_command(command->command, arguments[0]);
        exec_second_command(fd, command, ms);
    } else {
        command->command = init_command(command->command, arguments[1]);
        exec_first_command(fd, original_fd, command, ms);
    }
}
