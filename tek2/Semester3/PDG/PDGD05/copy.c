/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** copy.c
*/

#include "string.h"

size_t copy(const string_t *this, char *s, size_t n, size_t pos)
{
    size_t str_len = strlen(this->str);
    size_t copied = 0;
    size_t i = pos;
    size_t length;

    if (this && s && pos < strlen(this->str)) {
        while (i < str_len && copied < n) {
            s[copied] = this->str[i];
            copied++;
            i++;
        }
        length = strlen(this->str) - pos + 1;
        length = (length < n ? length : n);
        return length;
    }
    return 0;
}
