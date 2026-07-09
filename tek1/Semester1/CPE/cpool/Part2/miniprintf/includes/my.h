/*
** EPITECH PROJECT, 2023
** MY
** File description:
** Contains the prototypes of the functions exposed by libmy.a
*/

#include <stdlib.h>
#include <stdarg.h>

#ifndef MY
    #define MY

void my_putchar(char);
int my_put_nbr(int);
int my_putstr(char const *);
int my_strlen(char const *);
int find_flag(const char, va_list);
int mini_printf(const char *, ...);

#endif /*MY*/
