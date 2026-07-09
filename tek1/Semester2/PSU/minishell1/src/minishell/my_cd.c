/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_cd
*/

#include "../../include/minishell1.h"

int check_args(char **command, minishell_t *ms)
{
    char cwd[1024];
    char **my_command;
    char *path = NULL;

    if (command[1] == NULL
    || (command[1][0] == '~' && command[1][1] == '\0')) {
        getcwd(cwd, sizeof(cwd));
        ms->old_cwd = my_strdup(cwd);
        path = search_path(ms->env, "HOME=");
        chdir(path);
        return ITSSUCCESS;
    }
    if (command[1][0] == '-' && command[1][1] == '\0' && ms->old_cwd != NULL) {
        chdir(ms->old_cwd);
        return ITSSUCCESS;
    }
    return PASS;
}

int make_cd(char **command, minishell_t *ms)
{
    char cwd[1024];

    if (check_args(command, ms) == ITSSUCCESS)
        return ITSSUCCESS;
    getcwd(cwd, sizeof(cwd));
    ms->old_cwd = my_strdup(cwd);
    if (chdir(command[1]) != 0 && access(command[1], F_OK) != 0) {
        mini_printf("%s: No such file or directory.\n", command[1]);
        return PASS;
    }
    if (chdir(command[1]) != 0 && access(command[1], F_OK) == 0) {
        mini_printf("%s: Not a directory.\n", command[1]);
        return PASS;
    }
    return ITSSUCCESS;
}
