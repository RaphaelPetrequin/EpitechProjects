/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-bsminishell1-raphael.petrequin
** File description:
** minishell1
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/types.h>

#ifndef MINISHELL1_H_
    #define MINISHELL1_H_

// MY ENV
typedef struct minishell_s {
    char *old_cwd;
    char *actual_cwd;
    char **env;
} minishell_t;

// PRINTF FUNCTIONS
int my_put_nbr(int nb);
void my_putchar(char c);
int my_strlen(char const *str);
int my_putstr(char const *str);
int mini_printf(const char *format, ...);

// OTHER STR FUNCTIONS
int my_isalpha(char c);
int my_isalphanum(char c);
int my_str2len(char **env);
char *my_cleanstr(char *line);
char *my_strdup(char const *src);
char *my_strcat(char *dest, char const *src);
char *my_strcpy(char *dest, char const *src);
int my_strcmp(const char *s1, const char *s2);
int my_strncmp(char const *s1, char const *s2, int n);

// PATH FUNCTIONS
char *search_path(char **env, char *link_path);
char **get_paths(char *link_path, char *bin, int *nb_paths);

// MINISHELL FUNCTIONS
int minishell1(minishell_t *ms);
int command_known(char *command);
int make_env(char **command, char **env);
int make_cd(char **command, minishell_t *ms);
int make_setenv(char **command, minishell_t *ms);
int make_unsetenv(char **command, minishell_t *ms);
int make_unsetenv(char **command, minishell_t *ms);
int execute_command(char **command, minishell_t *ms);
int execute_bin(char **command, char **env, char **paths, int nb_paths);

// MY OTHER DEFINE
    // PROMPT
    #define RED "\033[31m"
    #define BOLD "\033[1m"
    #define CYAN "\033[36m"
    #define WHITE "\033[00m"
    #define DEFAULT "\033[0m"
    #define PROMPT BOLD CYAN"mYmInIsHeLl1" RED" ⤅ " DEFAULT WHITE

    // CONST
    #define PASS 1
    #define ITSFAIL 84
    #define ITSERROR 2
    #define ITSSUCCESS 0

#endif /* !MINISHELL1_H_ */
