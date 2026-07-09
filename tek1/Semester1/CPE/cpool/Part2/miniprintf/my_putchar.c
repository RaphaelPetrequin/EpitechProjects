/*
** EPITECH PROJECT, 2023
** MY_PUTCHAR
** File description:
** displays a char
*/

#include <unistd.h>
#include "includes/my.h"

void my_putchar(char c)
{
    write(1, &c, 1);
}
