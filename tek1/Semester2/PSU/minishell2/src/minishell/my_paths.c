/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell1-raphael.petrequin
** File description:
** my_paths
*/

#include "minishell2.h"

char *search_path(char **env, char *link_path)
{
    char *copy = my_strdup(link_path);
    char *result = NULL;

    for (; *env != 0; env++) {
        if (my_strncmp(*env, copy, my_strlen(copy)) == 0) {
            result = my_strdup(*env + my_strlen(copy));
            free(copy);
            return result;
        }
    }
    return NULL;
}

char **get_entire_paths(char **paths, char *bin, int nb_paths)
{
    int len_bin;
    int len_path = 0;
    char **full_paths = malloc(sizeof(char *) * (nb_paths + 1));

    if (bin == NULL)
        return NULL;
    len_bin = my_strlen(bin);
    for (int index = 0; paths[index] != 0; index++) {
        len_path = my_strlen(paths[index]);
        full_paths[index] = malloc(sizeof(char) * (len_path + len_bin + 2));
        full_paths[index] = my_strcpy(full_paths[index], paths[index]);
        full_paths[index] = my_strcat(full_paths[index], "/");
        full_paths[index] = my_strcat(full_paths[index], bin);
    }
    return full_paths;
}

char **get_paths(char *link_path, char *bin, int *nb_paths)
{
    char **paths = NULL;
    char *copy = my_strdup(link_path);
    char *token = NULL;
    int *ptr = nb_paths;

    token = strtok(copy, ":");
    while (token != NULL) {
        (*ptr)++;
        token = strtok(NULL, ":");
    }
    free(copy);
    paths = malloc(sizeof(char *) * (*ptr + 1));
    token = strtok(link_path, ":");
    for (int i = 0; token != NULL; i++) {
        paths[i] = my_strdup(token);
        token = strtok(NULL, ":");
    }
    paths[*ptr] = 0;
    paths = get_entire_paths(paths, bin, (*ptr));
    return paths;
}
