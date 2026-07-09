/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** my
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#ifndef MY_H
    #define MY_H

void *my_malloc(size_t size);
char **my_alloc_tab(int size);

bool safe_atoi(const char *str, int *out);
int safe_strcmp(const char *str1, const char *str2);

void my_free_tab(char **tab, int tab_size);
void my_free_tab_content(char **tab, int tab_size);
void my_free(void *ptr);
void my_free_fnct(void **ptr, void (*free_fnct)(void *));

int my_tab_len(char **tab);
void replace_first_null(char **tab, const char *str, size_t max_size);
char **my_str_to_word_array(const char *str, char delimiter);

#endif
