/*
** EPITECH PROJECT, 2024
** my_str_to_array
** File description:
** convert string to array with a delimiter
*/

#include "include/my.h"

int my_check_str(char *str, char del)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] != del)
            return 1;
    return 0;
}

int count_size(char *str, char del)
{
    int count;
    int i = 0;

    if (!str)
        return -84;
    count = 0;
    for (; str[i] != '\0'; i++) {
        while (str[i] == del && str[i + 1] != '\0')
            i++;
        if (str[i] != '\0' && str[i] != del &&
        (str[i + 1] != '\0' && str[i + 1] == del))
            count++;
    }
    if (str[i - 1] != del)
        count++;
    return count;
}

int pl_size(char *str, char del)
{
    int c = 0;

    if (my_strlen(str) == 0)
        return 0;
    for (; str[c] != '\0' && str[c] != del; c++);
    return c;
}

char **my_str_to_array(char *str, char del)
{
    int size = count_size(str, del);
    char **arr;
    int j = 0;
    int k = 0;

    if (size == -84 || my_strlen(str) == 0 || my_check_str(str, del) == 0)
        return NULL;
    arr = malloc(sizeof(char *) * (size + 1));
    for (int i = 0; j < size; i++) {
        for (; str[i] == del; i++);
        arr[j] = malloc(sizeof(char) * (pl_size(&str[i], del) + 1));
        for (k = 0; str[i] != '\0' && str[i] != del; k++) {
            arr[j][k] = str[i];
            i++;
        }
        arr[j][k] = '\0';
        j = (my_strlen(arr[j])) ? j + 1 : j;
    }
    arr[j] = NULL;
    return arr;
}
