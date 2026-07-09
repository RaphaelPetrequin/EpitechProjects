/*
** EPITECH PROJECT, 2023
** my_getnbr
** File description:
** day04 - task05
*/

#include "include/my.h"

int my_getnbr(char const *str)
{
    int c = 0;
    long int n = 0;
    int isneg = 1;

    if (str[0] == '\0')
        return (0);
    while (str[c] == '+' || str[c] == '-') {
        if (str[c] == '-')
            isneg = isneg * -1;
        c++;
    }
    for (c; str[c] >= '0' && str[c] <= '9' && str[c] != '\0'; c++) {
        n = n * 10;
        n = n + str[c] - 48;
        if (n * isneg < -2147483648 || n * isneg > 2147483647)
            return (0);
    }
    return (n * isneg);
}
