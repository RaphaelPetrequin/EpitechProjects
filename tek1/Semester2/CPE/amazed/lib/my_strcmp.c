/*
** EPITECH PROJECT, 2024
** lib
** File description:
** my_strcmp
*/

#include "include/my.h"

int my_strcmp(char const *s1, char const *s2)
{
    for (int i = 0; s1[i] != '\0' && s2[i] != '\0'; i++) {
        if (s1[i] < s2[i])
            return 1;
        if (s1[i] > s2[i])
            return 2;
    }
    if (my_strlen(s1) < my_strlen(s2))
        return (1);
    if (my_strlen(s1) > my_strlen(s2))
        return (2);
    return (0);
}
