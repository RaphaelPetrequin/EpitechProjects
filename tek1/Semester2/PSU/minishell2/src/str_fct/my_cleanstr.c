/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_cleanstr
*/

char *my_cleanstr(char *line)
{
    int i = 0;
    int j = 0;

    for (; line[i] == ' '; i++);
    for (; line[i] != '\n' && line[i] != '\0'; i++) {
        if (line[i] == '\t')
            line[i] = ' ';
        line[j] = line[i];
        j++;
    }
    line[j] = '\0';
    for (j = j - 1; line[j] == ' '; j--)
        line[j] = '\0';
    return line;
}
