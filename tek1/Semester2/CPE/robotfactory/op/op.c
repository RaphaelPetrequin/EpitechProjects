/*
** EPITECH PROJECT, 2024
** B-CPE
** File description:
** op
*/

#include "op.h"
#include "my_string.h"

////////////////////////////////////////////////////////////////
/// \brief op tab
///
/// \param op_tab[x][0] = (char *)       nemo
/// \param op_tab[x][1] = (int)         nb of args
/// \param op_tab[x][2] = (args_type_t)  type of args
/// \param op_tab[x][3] = (int)         code: 1 for live correspond to 0x01
/// \param op_tab[x][4] = (int)          nb of cycles needed to process exec
/// \param op_tab[x][5] = (char *)       comment
///
////////////////////////////////////////////////////////////////

op_t op_tab[] = {
    {"live", 1, {T_DIR}, 1, 10, "alive"},
    {"ld", 2, {T_DIR | T_IND, T_REG}, 2, 5, "load"},
    {"st", 2, {T_REG, T_IND | T_REG}, 3, 5, "store"},
    {"add", 3, {T_REG, T_REG, T_REG}, 4, 10, "addition"},
    {"sub", 3, {T_REG, T_REG, T_REG}, 5, 10, "soustraction"},
    {"and", 3, {T_REG | T_DIR | T_IND, T_REG | T_IND | T_DIR, T_REG}, 6, 6,
        "et (and  r1, r2, r3   r1&r2 -> r3"},
    {"or", 3, {T_REG | T_IND | T_DIR, T_REG | T_IND | T_DIR, T_REG}, 7, 6,
        "ou  (or   r1, r2, r3   r1 | r2 -> r3"},
    {"xor", 3, {T_REG | T_IND | T_DIR, T_REG | T_IND | T_DIR, T_REG}, 8, 6,
        "ou (xor  r1, r2, r3   r1^r2 -> r3"},
    {"zjmp", 1, {T_DIR}, 9, 20, "jump if zero"},
    {"ldi", 3, {T_REG | T_DIR | T_IND, T_DIR | T_REG, T_REG}, 10, 25,
        "load index"},
    {"sti", 3, {T_REG, T_REG | T_DIR | T_IND, T_DIR | T_REG}, 11, 25,
        "store index"},
    {"fork", 1, {T_DIR}, 12, 800, "fork"},
    {"lld", 2, {T_DIR | T_IND, T_REG}, 13, 10, "long load"},
    {"lldi", 3, {T_REG | T_DIR | T_IND, T_DIR | T_REG, T_REG}, 14, 50,
        "long load index"},
    {"lfork", 1, {T_DIR}, 15, 1000, "long fork"},
    {"aff", 1, {T_REG}, 16, 2, "aff"},
    {0, 0, {0}, 0, 0, 0}
};

int get_opcode(char *inst)
{
    for (int i = 0; op_tab[i].mnemonique; i++)
        if (my_strcmp(op_tab[i].mnemonique, inst) == 0)
            return op_tab[i].code;
    return -1;
}
