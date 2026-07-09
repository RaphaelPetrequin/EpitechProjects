/*
** EPITECH PROJECT, 2023
** B-AIA-200-STG-2-1-n4s-titouan.pradoura
** File description:
** manage_dir.c
*/

#include "my.h"

int front_cleared(float *info, int limit, int face)
{
    return info[face] > limit && info[face - 1] > limit &&
        info[face + 1] > limit && info[face - 2] > limit &&
        info[face + 2] > limit;
}

int turn(float dir, float rota, char **buf)
{
    if (dir < 0.0)
        rota *= -1;
    if (print_and_read_value("WHEELS_DIR:", rota, buf) == 84)
        return 84;
    if (is_ended(buf))
        return 1;
    return 0;
}

int manage_dir(char **buf, float *info)
{
    float dir = info[0] - info[31];

    if (front_cleared(info, 1500, 16))
        return turn(dir, 0.005, buf);
    if (front_cleared(info, 1000, 16))
        return turn(dir, 0.05, buf);
    if (front_cleared(info, 800, 16))
        return turn(dir, 0.10, buf);
    if (front_cleared(info, 600, 16))
        return turn(dir, 0.20, buf);
    if (front_cleared(info, 400, 16))
        return turn(dir, 0.40, buf);
    if (front_cleared(info, 200, 16))
        return turn(dir, 0.70, buf);
    return turn(dir, 1.00, buf);
}
