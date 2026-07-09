/*
** EPITECH PROJECT, 2024
** lib
** File description:
** my_strcapitalize
*/

#include "include/my.h"

char *my_strcapitalize(char *str)
{
    int i = 1;

    if (str[0] >= 97 && str[0] <= 122)
        str[0] = str[0] - 32;
    for (i; str[i] != '\0'; i++) {
        if ((str[i] >= 97 && str[i] <= 122) &&
            (str[i - 1] == ' ' ||
            str[i - 1] == '+' ||
            str[i - 1] == '-'))
            str[i] = str[i] - 32;
        if ((str[i] >= 65 &&
        str[i] <= 90) &&
        (str[i - 1] != ' ' &&
        str[i - 1] != '+' &&
        str[i - 1] != '-'))
            str[i] = str[i] + 32;
    }
    return (str);
}
