/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_isalpha
*/

int my_isalpha(char c)
{
    if (c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z')
        return (1);
    return (0);
}
