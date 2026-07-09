/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell2-raphael.petrequin
** File description:
** parsing
*/

#include "minishell2.h"

char **init_command(char **command, char *input)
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

static char **parse_semicolon(char **command, char *input)
{
    int i = 0;
    int len = 0;
    char *copy = my_strdup(input);
    char *token = strtok(copy, ";");

    for (; token != NULL; len++)
        token = strtok(NULL, ";");
    command = malloc(sizeof(char *) * (len + 1));
    command[len] = NULL;
    token = strtok(input, ";");
    for (; token != NULL; i++) {
        command[i] = token;
        token = strtok(NULL, ";");
    }
    free(copy);
    return command;
}

static void my_rev_list(command_t **begin)
{
    command_t *prev = NULL;
    command_t *current = *begin;
    command_t *next = NULL;

    while (current->next != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    *begin = prev;
}

static char *search_operator(char *command)
{
    for (int i = 0; command[i] != '\0'; i++) {
        if (command[i] == '>' && command[i + 1] != '>')
            return ">";
        if (command[i] == '>' && command[i + 1] == '>')
            return ">>";
        if (command[i] == '<')
            return "<";
        if (command[i] == '|')
            return "|";
    }
    return " ";
}

char **init_redirection_or_pipe(char *new_command)
{
    char **command = malloc(sizeof(char *) * 2);

    command[0] = my_strdup(new_command);
    command[1] = 0;
    return command;
}

int pipe_alone(char *input)
{
    int i = 0;

    for (; input[i] != '\0'; i++);
    if (input[i - 1] == '|') {
        mini_printf("Invalid null command.\n");
        return ITSFAIL;
    }
    return ITSSUCCESS;
}

void create_linked_command(command_t **command, char *new_command)
{
    command_t *element = malloc(sizeof(*element));

    element->operator = my_strdup(search_operator(new_command));
    if (my_strcmp(element->operator, ">") == 0
    || my_strcmp(element->operator, ">>") == 0
    || my_strcmp(element->operator, "<") == 0
    || my_strcmp(element->operator, "|") == 0)
        element->command = init_redirection_or_pipe(new_command);
    else
        element->command = init_command(element->command, new_command);
    element->next = *command;
    *command = element;
}

command_t *parse_input(command_t *command, char *input)
{
    char **new_command = NULL;
    int i = 0;

    if (handle_ambiguous_output(input) == ITSFAIL)
        return NULL;
    if (handle_ambiguous_input(input) == ITSFAIL)
        return NULL;
    if (pipe_alone(input) == ITSFAIL)
        return NULL;
    new_command = parse_semicolon(new_command, input);
    for (i = 0; new_command[i] != NULL; i++)
        create_linked_command(&command, new_command[i]);
    my_rev_list(&command);
    return command;
}
