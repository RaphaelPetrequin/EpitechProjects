/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** append_s.c
*/

#include "string.h"

void append_s(string_t *this, const string_t *ap)
{
    size_t current_len;
    size_t append_len;

    if (this && ap && ap->str) {
        current_len = this->str ? strlen(this->str) : 0;
        append_len = strlen(ap->str);
        this->str = realloc(this->str, current_len + append_len + 1);
        if (this->str)
            strcpy(this->str + current_len, ap->str);
    }
}
