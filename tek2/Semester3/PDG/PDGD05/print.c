/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** print.c
*/

#include "string.h"
#include <stdio.h>

void print(const string_t *this)
{
    if (!this || !this->str)
        return;
    printf("%s", this->str);
}
