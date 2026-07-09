/*
** EPITECH PROJECT, 2024
** robot
** File description:
** robot
*/

#include "../op/op.h"
#include <arpa/inet.h>
#include <sys/stat.h>
#include <stdbool.h>
#include <stdio.h>

#ifndef ROBOT_H_
    #define ROBOT_H_

typedef struct str_temp_s {
    int word_idx;
    int word_len;
    int num_words;
    int start;
    int in;
} str_temp_t;

typedef struct asm_s {
    char **cache;
    char *filename;
} asm_t;

typedef struct inst_s {
    char *name;
} inst_t;

uint32_t my_htonl(uint32_t value);
uint16_t my_htons(uint16_t value);
int remove_comment(asm_t *my_asm);
int create_cor_file(asm_t *my_asm);
int wrong_arg_reg(char c, int type);
int wrong_arg_dir(char c, int type);
int wrong_arg_ind(char c, int type);
int check_instructions(asm_t *my_asm);
int parse_arguments(int argc, char **argv);
int read_file(FILE *file, long file_size, asm_t *my_asm);
void write_instructions(FILE *cor_file, asm_t *my_asm);
int parse_and_stock_instructions(inst_t *inst, asm_t *my_asm, int *prog_size);

#endif /* !ROBOT_H_ */
