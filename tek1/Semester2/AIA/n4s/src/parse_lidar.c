/*
** EPITECH PROJECT, 2023
** B-AIA-200-STG-2-1-n4s-titouan.pradoura
** File description:
** parse_lidar.c
*/


#include "my.h"

float *init_info(char *buf)
{
    int i = 0;
    char *token = NULL;
    char *copy = strdup(buf);
    float *info = NULL;

    info = malloc(sizeof(float) * 33);
    info[32] = -1;
    token = strtok(copy, ":");
    while (token) {
        info[i] = atof(token);
        token = strtok(NULL, ":");
        i++;
    }
    free(copy);
    return info;
}

float *parse_lidar(char *buf)
{
    char *ptr_start = strdup(buf);
    char *end = strstr(ptr_start, "No further");
    int end_index = (end - ptr_start) - 1;
    float *info;

    if (strstr(ptr_start, "No errors")) {
        ptr_start += 22;
        if (!ptr_start || atof(ptr_start) == 0)
            return NULL;
        ptr_start[end_index - 22] = '\0';
        info = init_info(ptr_start);
        return info;
    } else {
        return NULL;
    }
}
