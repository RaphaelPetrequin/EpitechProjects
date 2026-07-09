/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** my_malloc
*/

#include "my.h"

#include <stdio.h>
#include <errno.h>

/*@brief
* Allocates memory of the specified size and checks for allocation failure.
* If allocation fails, it prints an error message and exits the program
*
* @param size The size of memory to allocate.
* @return A pointer to the allocated memory.
*/
void *my_malloc(size_t size)
{
    void *ptr = malloc(size);

    if (!ptr) {
        fprintf(stderr, "Memory allocation failed: %s\n", strerror(errno));
        exit(84);
    }
    return ptr;
}
