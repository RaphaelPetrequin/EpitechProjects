/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-robotfactory-leo.quinzler
** File description:
** my_htonl
*/

#include "robot.h"

uint32_t my_htonl(uint32_t value)
{
    return ((value & 0xFF) << 24)
        | ((value & 0xFF00) << 8)
        | ((value & 0xFF0000) >> 8)
        | ((value & 0xFF000000) >> 24);
}

uint16_t my_htons(uint16_t value)
{
    return ((value & 0xFF) << 8)
        | ((value & 0xFF00) >> 8);
}
