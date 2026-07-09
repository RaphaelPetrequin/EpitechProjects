/*
** EPITECH PROJECT, 2023
** B-AIA-200-STG-2-1-n4s-titouan.pradoura
** File description:
** manage_speed.c
*/

#include "my.h"

static int change_speed(float speed, char **buf)
{
    if (print_and_read_value("CAR_FORWARD:", speed, buf) == 84)
        return 84;
    return is_ended(buf);
}

int manage_speed(float *info, char **buf)
{
    float speed = 0.40;

    if (front_cleared(info, 2500, 16))
        return change_speed(speed * 2, buf);
    if (front_cleared(info, 2250, 16))
        return change_speed(speed * 1.85, buf);
    if (front_cleared(info, 2000, 16))
        return change_speed(speed * 1.7, buf);
    if (front_cleared(info, 1500, 16))
        return change_speed(speed * 1.5, buf);
    if (front_cleared(info, 1000, 16))
        return change_speed(speed, buf);
    if (front_cleared(info, 750, 16))
        return change_speed(speed * 0.7, buf);
    if (front_cleared(info, 500, 16))
        return change_speed(speed * 0.3, buf);
    if (front_cleared(info, 100, 16))
        return change_speed(speed * 0.07, buf);
    return change_speed(speed * 0.05, buf);
}
