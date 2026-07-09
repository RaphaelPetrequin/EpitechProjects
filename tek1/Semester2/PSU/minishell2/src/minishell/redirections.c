/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell2-raphael.petrequin
** File description:
** redirections
*/

#include "minishell2.h"

static char **parse_redirection_output(char **command, char *input)
{
    int i = 0;
    int len = 0;
    char *copy = my_strdup(input);
    char *token = strtok(copy, ">");

    for (; token != NULL; len++)
        token = strtok(NULL, ">");
    command = malloc(sizeof(char *) * (len + 1));
    command[len] = NULL;
    token = strtok(input, ">");
    for (; token != NULL; i++) {
        command[i] = token;
        token = strtok(NULL, ">");
    }
    free(copy);
    return command;
}

int execute_redirection_output(command_t *command, minishell_t *ms,
    char *redirection)
{
    char *bin = command->command[0];
    char **arguments = parse_redirection_output(arguments, bin);
    int fd;
    int original_fd = dup(STDOUT_FILENO);

    arguments[1] = my_cleanstr(arguments[1]);
    if (my_strcmp(redirection, ">") == 0)
        fd = open(arguments[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (my_strcmp(redirection, ">>") == 0)
        fd = open(arguments[1], O_WRONLY | O_CREAT | O_APPEND, 0644);
    command->command = init_command(command->command, arguments[0]);
    dup2(fd, STDOUT_FILENO);
    close(fd);
    execute(ms, command);
    dup2(original_fd, STDOUT_FILENO);
}

int is_redirection_output(char *operator)
{
    if (my_strcmp(operator, ">") == 0)
        return ITSSUCCESS;
    if (my_strcmp(operator, ">>") == 0)
        return ITSSUCCESS;
    return PASS;
}

static char **parse_redirection_input(char **command, char *input)
{
    int i = 0;
    int len = 0;
    char *copy = my_strdup(input);
    char *token = strtok(copy, "<");

    for (; token != NULL; len++)
        token = strtok(NULL, "<");
    command = malloc(sizeof(char *) * (len + 1));
    command[len] = NULL;
    token = strtok(input, "<");
    for (; token != NULL; i++) {
        command[i] = token;
        token = strtok(NULL, "<");
    }
    free(copy);
    return command;
}

int execute_redirection_input(command_t *command, minishell_t *ms,
    char *redirection)
{
    char *bin = command->command[0];
    char **arguments = parse_redirection_input(arguments, bin);
    int fd;
    int original_fd = dup(STDIN_FILENO);

    arguments[1] = my_cleanstr(arguments[1]);
    if (my_strcmp(redirection, "<") == 0)
        fd = open(arguments[1], O_RDONLY);
    if (fd < 0) {
        mini_printf("%s: No such file or directory.\n", arguments[1]);
        return ITSFAIL;
    }
    command->command = init_command(command->command, arguments[0]);
    dup2(fd, STDIN_FILENO);
    close(fd);
    execute(ms, command);
    dup2(original_fd, STDIN_FILENO);
}

int is_redirection_input(char *operator)
{
    if (my_strcmp(operator, "<") == 0)
        return ITSSUCCESS;
    return PASS;
}
