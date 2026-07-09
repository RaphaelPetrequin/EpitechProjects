/*
** EPITECH PROJECT, 2024
** MY_STRLEN
** File description:
** Returns the nbr of chars found
*/

int my_strlen(char const *str)
{
    int i = 0;

    for (i; str[i] != '\0'; i++);
    return (i);
}
