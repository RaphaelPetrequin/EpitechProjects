/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-bsminishell1-raphael.petrequin
** File description:
** minishell1
*/

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/types.h>

#ifndef MINISHELL2_H_
    #define MINISHELL2_H_

// MY COMMANDS
typedef struct command_s {
    char *init_val;
    char **command;
    char *operator;
    struct command_s *next;
} command_t;
// pas de double output

// MY MINISHELL
typedef struct minishell_s {
    command_t *command;
    char **env;
    char *old_cwd;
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
int minishell2(minishell_t *ms);
int execute(minishell_t *ms, command_t *st_command);
    // PARSE
command_t *parse_input(command_t *command, char *input);
    // COMMANDS
char **init_command(char **command, char *input);
int command_known(char *command);
int make_env(char **command, char **env);
int make_cd(char **command, minishell_t *ms);
int make_setenv(char **command, minishell_t *ms);
int make_unsetenv(char **command, minishell_t *ms);
int make_unsetenv(char **command, minishell_t *ms);
int execute_command(char **command, minishell_t *ms);
    // BIN
int execute_bin(minishell_t *ms, char **command, char **paths, int nb_paths);
    // REDIRECTIONS
int is_redirection_output(char *operator);
int execute_redirection_output(command_t *command, minishell_t *ms,
    char *redirection);
int is_redirection_input(char *operator);
int execute_redirection_input(command_t *command, minishell_t *ms,
    char *redirection);
    // HANDLE AMBIGUOUS
int handle_ambiguous_output(char *input);
int handle_ambiguous_input(char *input);
    // PIPE
int execute_pipe(command_t *command, minishell_t *ms);
int is_pipe(char *operator);

// MY OTHER DEFINE
    // PROMPT
    #define RED "\033[31m"
    #define BOLD "\033[1m"
    #define CYAN "\033[36m"
    #define WHITE "\033[00m"
    #define DEFAULT "\033[0m"
    #define PROMPT BOLD CYAN"mYmInIsHeLl2" RED" ⤅ " DEFAULT WHITE

    // CONST
    #define PASS 1
    #define ITSFAIL 84
    #define ITSERROR 2
    #define ITSSUCCESS 0

#endif /* !MINISHELL2_H_ */
