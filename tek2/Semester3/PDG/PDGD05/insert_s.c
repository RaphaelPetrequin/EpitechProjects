/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** insert_s.c
*/

#include "string.h"

void insert_s(string_t *this, size_t pos, const string_t *str)
{
    if (this && str)
        insert_c(this, pos, str->str);
}
