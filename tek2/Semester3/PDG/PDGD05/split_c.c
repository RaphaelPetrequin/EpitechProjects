/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** split_c.c
*/

#include "string.h"

char **split_c(const string_t *this, char separator)
{
    char **result = NULL;
    size_t count = 0;
    size_t len = 0;
    size_t token_len = 0;
    size_t start = 0;

    if (!this || !this->str)
        return NULL;
    len = strlen(this->str);
    for (size_t i = 0; i <= len; i++) {
        if (this->str[i] == separator || this->str[i] == '\0') {
            token_len = i - start;
            result = realloc(result, (count + 2) * sizeof(char *));
            result[count] = strndup(this->str + start, token_len);
            count++;
            result[count] = NULL;
            start = i + 1;
        }
    }
    return result;
}
