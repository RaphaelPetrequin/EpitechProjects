/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** execute_bin
*/

#include "minishell2.h"

void wait_child(pid_t child_pid)
{
    int status;
    int exit_status;
    int signal_num;

    waitpid(child_pid, &status, 0);
    signal_num = WTERMSIG(status);
    if (signal_num == SIGSEGV)
        mini_printf("Segmentation fault\n");
}

int execute_path(char **command, char **env, char **paths, int index)
{
    pid_t child_pid = 0;

    if (access(paths[index], F_OK) != -1) {
        child_pid = fork();
        if (child_pid == 0)
            execve(paths[index], command, env);
        else
            wait_child(child_pid);
    } else
        return ITSFAIL;
    return ITSSUCCESS;
}

void print_error(char *command, struct stat *file_stat, int i, int nb_paths)
{
    if (i == nb_paths) {
        if (stat(command, file_stat) != 0)
            mini_printf("%s: Command not found.\n", command);
        if (stat(command, file_stat) == 0)
            mini_printf("%s: Permission denied.\n", command);
    }
}

int make_execve(char **command, char **env, struct stat *file_stat)
{
    pid_t child_pid = 0;

    child_pid = fork();
    if (child_pid == 0) {
        if (execve(command[0], command, env) == -1) {
            mini_printf(\
            "%s: Exec format error. Wrong Architecture.\n", command[0]);
            exit(ITSERROR);
        }
    } else {
        wait_child(child_pid);
    }
    return ITSSUCCESS;
}

int execute_bin(minishell_t *ms, char **command, char **paths, int nb_paths)
{
    int index = 0;
    struct stat file_stat;

    if (access(command[0], X_OK) != -1
    && stat(command[0], &file_stat) == 0 && S_ISREG(file_stat.st_mode)) {
        if (make_execve(command, ms->env, &file_stat) == ITSSUCCESS)
            return ITSSUCCESS;
        return ITSERROR;
    }
    for (; index != nb_paths; index++) {
        if (paths == NULL)
            return PASS;
        if (execute_path(command, ms->env, paths, index) == ITSSUCCESS)
            return ITSSUCCESS;
    }
    print_error(command[0], &file_stat, index, nb_paths);
    return ITSERROR;
}
