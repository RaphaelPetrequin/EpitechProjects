/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-robotfactory-leo.quinzler
** File description:
** write_instructions
*/

#include "robot.h"
#include "my_stdio.h"
#include "my_string.h"
#include "my_stdlib.h"

static char calculate_coding_byte(char **params, int count)
{
    char coding_byte = 0;
    int shift = 6;

    for (int i = 1; i < count; i++) {
        switch (params[i][0]) {
            case 'r':
                coding_byte |= (0x01 << shift);
                break;
            case DIRECT_CHAR:
                coding_byte |= (0x02 << shift);
                break;
            default:
                coding_byte |= (0x03 << shift);
                break;
        }
        shift -= 2;
    }
    return coding_byte;
}

static void convert_params(int i, char **params, FILE *cor_file)
{
    uint8_t reg = 0;
    uint32_t dir_value = 0;
    uint32_t ind_value = 0;
    int value = 0;
    char *param = NULL;

    if (params[i][0] == 'r') {
        reg = my_atoi(params[i] + 1);
        fwrite(&reg, sizeof(uint8_t), 1, cor_file);
    } else {
        param = params[i] + ((params[i][0] == DIRECT_CHAR) ? 1 : 0);
        value = my_atoi(param);
        if (params[i][0] == DIRECT_CHAR) {
            dir_value = my_htonl(value);
            fwrite(&dir_value, sizeof(uint32_t), 1, cor_file);
        } else {
            ind_value = my_htons((uint16_t)value);
            fwrite(&ind_value, sizeof(uint16_t), 1, cor_file);
        }
    }
}

static void write_params(FILE *cor_file, char **params, int count)
{
    for (int i = 1; i < count; i++) {
        convert_params(i, params, cor_file);
    }
}

static void write_instruction(FILE *cor_file, char **params,
    int opcode, int count)
{
    char coding_byte;

    fwrite(&opcode, sizeof(char), 1, cor_file);
    if (opcode != 0x01
        && opcode != 0x09
        && opcode != 0x0c
        && opcode != 0x0f) {
        coding_byte = calculate_coding_byte(params, count);
        fwrite(&coding_byte, sizeof(char), 1, cor_file);
    }
    write_params(cor_file, params, count);
}

static void compare_nemo(char **tmp, int *i, int *opcode)
{
    for (int j = 0; op_tab[j].mnemonique; j++) {
        if (my_strcmp(tmp[(*i)], op_tab[j].mnemonique) == 0) {
            (*opcode) = get_opcode(tmp[(*i)]);
            break;
        }
    }
    if ((*opcode) == -1)
        (*i)++;
}

static void start_writing_instructions(FILE *cor_file, char **tmp)
{
    int i = 0;
    int opcode = -1;
    int count = 0;

    while (tmp[i] && opcode == -1) {
        compare_nemo(tmp, &i, &opcode);
    }
    count = count_array(tmp + i);
    write_instruction(cor_file, tmp + i, opcode, count);
}

static void stock_my_lines(asm_t *my_asm, int i, FILE *cor_file)
{
    char **tmp = my_str_to_word_array_spaces(my_asm->cache[i]);

    start_writing_instructions(cor_file, tmp);
    free_word_array(tmp);
}

static void parse_all_instructions(asm_t *my_asm, FILE * cor_file)
{
    for (int i = 0; my_asm->cache[i]; i++) {
        if (my_strstr(my_asm->cache[i], ".name") != NULL ||
            my_strstr(my_asm->cache[i], ".comment") != NULL ||
            my_strlen(my_asm->cache[i]) == 0) {
            continue;
        }
        stock_my_lines(my_asm, i, cor_file);
    }
}

void write_instructions(FILE *cor_file, asm_t *my_asm)
{
    parse_all_instructions(my_asm, cor_file);
    return;
}
