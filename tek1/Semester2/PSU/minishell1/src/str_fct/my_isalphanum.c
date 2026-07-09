/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_alphanum
*/

int my_isalphanum(char c)
{
    if (c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z'
    || c >= '0' && c <= '9')
        return (1);
    return (0);
}
