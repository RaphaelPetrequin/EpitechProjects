/*
** EPITECH PROJECT, 2024
** B-AIA-200-STG-2-1-n4s-titouan.pradoura
** File description:
** stop
*/

#include "my.h"

int stop_car(char *buf, size_t len, int result)
{
    if (result)
        dprintf(2, "%s\n", buf);
    if (print_and_read("CAR_FORWARD:0\n", &buf) == 84)
        return 84;
    dprintf(2, "%s\n", buf);
    sleep(2);
    if (print_and_read("STOP_SIMULATION\n", &buf) == 84)
        return 84;
    dprintf(2, "%s\n", buf);
    return 0;
}
