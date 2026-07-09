/*
** EPITECH PROJECT, 2023
** my.h
** File description:
** mine
*/

#ifndef MY_H
    #define MY_H
    #include <fcntl.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <stddef.h>
    #include <stdarg.h>
    #include <sys/stat.h>
    #include <sys/types.h>

int my_put_nbr(int nb);
void my_putchar(char c);
char *my_revstr(char *str);
int my_putstr(char const *str);
int my_strlen(char const *str);
int my_getnbr(char const *str);
char *my_strdup(char const *src);
char *my_strcapitalize(char *str);
char *my_strcat(char *s1, char *s2);
char **my_str_to_array(char *str, char del);
int my_strcmp(char const *s1, char const *s2);
int my_strncmp(char const *s1, char const *s2, int n);
char **my_str_to_word_array_condition(char *str, char *condition);
#endif
