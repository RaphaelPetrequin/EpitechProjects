/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** my_free
*/

#include "my.h"

/**
 * @brief Frees memory pointed to by ptr using the specified free function.
 * If free_fnct is NULL, it uses the standard free function.
 * After freeing, it sets ptr to NULL to avoid dangling pointers.
 *
 * @param ptr Pointer to the memory to be freed.
 * @param free_fnct Pointer to a custom free function.
 */
void my_free_fnct(void **ptr, void (*free_fnct)(void *))
{
    if (ptr && *ptr) {
        if (free_fnct) {
            free_fnct(*ptr);
        } else {
            my_free(*ptr);
            return;
        }
        *ptr = NULL;
    }
}
