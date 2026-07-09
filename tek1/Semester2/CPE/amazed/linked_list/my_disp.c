/*
** EPITECH PROJECT, 2023
** organized
** File description:
** display functions
*/

#include "../include/my.h"

int disp_list(input_t **data)
{
    input_t *tmp = *data;

    while (tmp != NULL) {
        tmp = tmp->next;
    }
    return (0);
}
