/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** substr.c
*/

#include "string.h"

void check_offset_length(int *offset, int *length, int str_len)
{
    if ((*length) < 0) {
        (*length) = -(*length);
        (*offset) = (*offset) - (*length);
    }
    if ((*offset) < 0) {
        (*offset) += str_len;
        if ((*offset) < 0)
            (*offset) = 0;
    }
}

string_t *substr(const string_t *this, int offset, int length)
{
    int str_len;
    string_t *substr_obj;
    char *substr_str;

    if (!this || !this->str)
        return NULL;
    str_len = strlen(this->str);
    check_offset_length(&offset, &length, str_len);
    if (offset >= str_len || length <= 0)
        return NULL;
    if (offset + length > str_len)
        length = str_len - offset;
    substr_obj = malloc(sizeof(string_t));
    substr_str = malloc(length + 1);
    strncpy(substr_str, this->str + offset, length);
    substr_str[length] = '\0';
    string_init(substr_obj, substr_str);
    free(substr_str);
    return substr_obj;
}
