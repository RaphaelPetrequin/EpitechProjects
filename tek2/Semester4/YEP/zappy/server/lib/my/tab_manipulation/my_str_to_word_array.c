/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** my_str_to_word_array
*/

#include "my.h"
#include <stdbool.h>

static size_t count_words(const char *str, char delimiter)
{
    size_t count = 0;
    bool in_word = false;

    while (*str) {
        if (*str != delimiter && !in_word) {
            count++;
            in_word = true;
            str++;
            continue;
        }
        if (*str == delimiter) {
            in_word = false;
        }
        str++;
    }
    return count;
}

char **my_str_to_word_array(const char *str, char delimiter)
{
    char **result = NULL;
    char *cpy = strdup(str);
    char delim[2] = { delimiter, '\0' };
    size_t count = count_words(cpy, delimiter);
    size_t index = 0;
    char *token = NULL;

    result = my_alloc_tab((int)count);
    token = strtok(cpy, delim);
    while (token != NULL) {
        if (index < count) {
            result[index] = strdup(token);
            index++;
        }
        token = strtok(NULL, delim);
    }
    my_free(cpy);
    return result;
}
