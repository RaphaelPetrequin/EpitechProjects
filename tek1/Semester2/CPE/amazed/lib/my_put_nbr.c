/*
** EPITECH PROJECT, 2023
** my_put_nbr
** File description:
** Day03 - Task07
*/

#include "include/my.h"

int my_put_nbr(int nb)
{
    long int unb = nb;

    if (nb < 0) {
        my_putchar('-');
        unb = (long)nb * -1;
    }
    if (unb >= 10)
        my_put_nbr(unb / 10);
    my_putchar(unb % 10 + 48);
}
