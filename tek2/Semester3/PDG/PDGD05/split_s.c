/*
** EPITECH PROJECT, 2024
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** split_s.c
*/

#include "string.h"

string_t **split_s(const string_t *this, char separator)
{
    size_t count = 0;
    char **c_strings = NULL;
    string_t **result = NULL;

    if (!this || !this->str)
        return NULL;
    c_strings = split_c(this, separator);
    if (!c_strings)
        return NULL;
    for (; c_strings[count] != NULL; count++);
    result = malloc(sizeof(*result) * (count + 1));
    for (size_t i = 0; i < count; i++) {
        result[i] = malloc(sizeof(string_t));
        string_init(result[i], c_strings[i]);
        free(c_strings[i]);
    }
    free(c_strings);
    result[count] = NULL;
    return result;
}
