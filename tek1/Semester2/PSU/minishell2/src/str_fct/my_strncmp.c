/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_strncmp
*/

int my_strncmp(char const *s1, char const *s2, int n)
{
    for (int i = 0; i < n; i++) {
        if ((s1[i] - s2[i]) != 0) {
            return (s1[i] - s2[i]);
        }
    }
    return (0);
}
