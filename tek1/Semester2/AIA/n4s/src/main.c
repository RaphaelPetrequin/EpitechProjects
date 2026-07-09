/*
** EPITECH PROJECT, 2024
** Need4Steck
** File description:
** main
*/

#include "my.h"

int is_ended(char **buf)
{
    return (strstr(*buf, "Track Cleared") != NULL);
}

int check_turns(char **buf, size_t len)
{
    float *info = NULL;
    int result = 0;

    print_and_read("GET_INFO_LIDAR\n", buf);
    if (is_ended(buf))
        return 1;
    if (strstr(*buf, "Cleared:") != NULL)
        return 0;
    info = parse_lidar(*buf);
    if (info == NULL) {
        return 0;
    } else {
        result = manage_dir(buf, info);
        if (result != 0)
            return result;
        result = manage_speed(info, buf);
        if (result != 0)
            return result;
    }
    free(info);
    return 0;
}

int main(void)
{
    char *buf = NULL;
    size_t len = 0;
    int result = 0;

    if (start_sim_and_car(&buf, len) == 84)
        return 84;
    while (is_ended(&buf) == 0 && result == 0) {
        result = check_turns(&buf, len);
        if (result == 84)
            return 84;
    }
    return stop_car(buf, len, result);
}
