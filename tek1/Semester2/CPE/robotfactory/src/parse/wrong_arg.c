/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-robotfactory-leo.quinzler
** File description:
** wrong_arg
*/

#include "robot.h"

int wrong_arg_reg(char c, int type)
{
    if (c == 'r' && type != T_REG
    && type != T_REG + T_DIR
    && type != T_REG + T_IND
    && type != T_REG + T_DIR + T_IND)
        return 84;
    return 0;
}

int wrong_arg_dir(char c, int type)
{
    if (c == '%' && type != T_DIR
    && type != T_DIR + T_REG
    && type != T_DIR + T_IND
    && type != T_DIR + T_REG + T_IND)
        return 84;
    return 0;
}

int wrong_arg_ind(char c, int type)
{
    if (c != 'r' && c != '%'
    && type != T_IND
    && type != T_IND + T_REG
    && type != T_IND + T_DIR
    && type != T_IND + T_REG + T_DIR)
        return 84;
    return 0;
}
