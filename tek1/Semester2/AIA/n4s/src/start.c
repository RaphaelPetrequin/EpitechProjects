/*
** EPITECH PROJECT, 2024
** B-AIA-200-STG-2-1-n4s-titouan.pradoura
** File description:
** start
*/

#include "my.h"

int start_sim_and_car(char **buf, size_t len)
{
    if (print_and_read("START_SIMULATION\n", buf) == 84)
        return 84;
    dprintf(2, "start: %s\n", (*buf));
    if (print_and_read("WHEELS_DIR:0.00\n", buf) == 84)
        return 84;
    if (print_and_read("CAR_FORWARD:0.0\n", buf) == 84)
        return 84;
    dprintf(2, "car forward: %s", (*buf));
    return 0;
}
