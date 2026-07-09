/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** execute_command
*/

#include "minishell2.h"

int make_exit(void)
{
    my_putstr("exit\n");
    exit(ITSSUCCESS);
}

int execute_command(char **command, minishell_t *ms)
{
    if (my_strcmp(command[0], "env") == ITSSUCCESS)
        return make_env(command, ms->env);
    if (my_strcmp(command[0], "setenv") == ITSSUCCESS)
        return make_setenv(command, ms);
    if (my_strcmp(command[0], "unsetenv") == ITSSUCCESS)
        return make_unsetenv(command, ms);
    if (my_strcmp(command[0], "cd") == ITSSUCCESS)
        return make_cd(command, ms);
    if (my_strcmp(command[0], "exit") == ITSSUCCESS)
        return make_exit();
}

int command_known(char *command)
{
    if (command == NULL)
        return PASS;
    if ((my_strcmp(command, "env") == ITSSUCCESS)
    || (my_strcmp(command, "setenv") == ITSSUCCESS)
    || (my_strcmp(command, "unsetenv") == ITSSUCCESS)
    || (my_strcmp(command, "cd") == ITSSUCCESS)
    || (my_strcmp(command, "exit") == ITSSUCCESS))
        return ITSSUCCESS;
    return PASS;
}
