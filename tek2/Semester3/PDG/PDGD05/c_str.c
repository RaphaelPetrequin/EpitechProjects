/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** c_str.c
*/

#include "string.h"

const char *c_str(const string_t *this)
{
    if (this)
        return this->str;
    return NULL;
}
