/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-robotfactory-leo.quinzler
** File description:
** instructions
*/

#include "robot.h"
#include "my_stdio.h"
#include "my_string.h"
#include "my_stdlib.h"

static void get_program_size(char **tmp, int *prog_size, int k)
{
    if (my_strcmp(tmp[k], "live")
        && my_strcmp(tmp[k], "zjmp")
        && my_strcmp(tmp[k], "fork")
        && my_strcmp(tmp[k], "lfork"))
        (*prog_size)++;
}

static void what_char(char **tmp, int *prog_size, int k)
{
    if (my_strcmp(tmp[k], "zjmp") == 0
        || my_strcmp(tmp[k], "fork") == 0
        || my_strcmp(tmp[k], "ldi") == 0
        || my_strcmp(tmp[k], "sti") == 0)
        (*prog_size) += 2;
    else
        (*prog_size) += 4;
}

static void args_size(char **tmp, int nbr_args, int *prog_size, int k)
{
    for (int i = k; i < nbr_args + 1; i++) {
        switch (tmp[i][0]) {
            case 'r':
                (*prog_size)++;
                break;
            case DIRECT_CHAR:
                what_char(tmp, prog_size, k);
                break;
            default:
                (*prog_size) += 2;
        }
    }
}

int check_right_args(char **tmp, int j, int k)
{
    int cpt = 0;

    for (int i = k + 1; tmp[i] != NULL; i++) {
        if (wrong_arg_reg(tmp[i][0], op_tab[j].type[cpt]) == 84)
            return 84;
        if (wrong_arg_dir(tmp[i][0], op_tab[j].type[cpt]) == 84)
            return 84;
        if (wrong_arg_ind(tmp[i][0], op_tab[j].type[cpt]) == 84)
            return 84;
        cpt++;
    }
    return 0;
}

static int check_if_ok(char **tmp, int j, int k, int *prog_size)
{
    int arg_count = 0;

    for (int l = k + 1; tmp[l] != NULL; l++) {
        if (tmp[l][my_strlen(tmp[l]) - 1] != ','
        && tmp[l + 1] != NULL)
            return 84;
        arg_count++;
    }
    if (arg_count != op_tab[j].nbr_args)
        return 84;
    if (check_right_args(tmp, j, k) == 84)
        return 84;
    get_program_size(tmp, prog_size, k);
    args_size(tmp, op_tab[j].nbr_args, prog_size, k);
    return 0;
}

static int parse_nemo(char **tmp, int j, int *prog_size)
{
    for (int k = 0; tmp[k]; k++)
        if (my_strcmp(op_tab[j].mnemonique, tmp[k]) == 0)
            return check_if_ok(tmp, j, k, prog_size);
    return 0;
}

static int parse_all_nemo(asm_t *my_asm, int i, int *prog_size)
{
    char **tmp = my_str_to_word_array_spaces(my_asm->cache[i]);

    for (int j = 0; op_tab[j].mnemonique; j++)
        if (parse_nemo(tmp, j, prog_size) == 84)
            return 84;
    free_word_array(tmp);
    return 0;
}

int parse_and_stock_instructions(inst_t *inst, asm_t *my_asm, int *prog_size)
{
    for (int i = 0; my_asm->cache[i]; i++) {
        if (my_strstr(my_asm->cache[i], ".name") != NULL ||
            my_strstr(my_asm->cache[i], ".comment") != NULL ||
            my_strlen(my_asm->cache[i]) == 0) {
            continue;
        }
        if (parse_all_nemo(my_asm, i, prog_size) == 84)
            return 84;
    }
    (void)inst;
    return 0;
}
