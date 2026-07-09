/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** my_free
*/

#include "my.h"

void my_free(void *ptr)
{
    if (ptr) {
        free(ptr);
        ptr = NULL;
    }
}
