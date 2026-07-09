/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-robotfactory-leo.quinzler
** File description:
** create_cor
*/

#include "robot.h"
#include "my_stdio.h"
#include "my_stdlib.h"
#include "my_string.h"

char *clean_str(char *str, char c)
{
    char *new_str = malloc(my_strlen(str) + 1);
    int j = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != c) {
            new_str[j] = str[i];
            j++;
        }
    }
    new_str[j] = '\0';
    my_strcpy(str, new_str);
    free(new_str);
    return str;
}

void parse_and_stock_header(header_t *header, asm_t *my_asm)
{
    header->magic = my_htonl((uint32_t)(COREWAR_EXEC_MAGIC));
    my_strncpy(header->prog_name, my_trim(clean_str(my_asm->cache[0], '\"'))
        + my_strlen(NAME_CMD_STRING) + 1, PROG_NAME_LENGTH);
    header->prog_name[PROG_NAME_LENGTH] = '\0';
    my_strncpy(header->comment, my_trim(clean_str(my_asm->cache[1], '\"'))
        + my_strlen(COMMENT_CMD_STRING) + 1, COMMENT_LENGTH);
    header->comment[COMMENT_LENGTH] = '\0';
}

int write_header(FILE *cor_file, asm_t *my_asm)
{
    header_t header;
    inst_t *inst = NULL;
    int prog_size = 0;

    my_memset(&header, 0, sizeof(header_t));
    parse_and_stock_header(&header, my_asm);
    if (parse_and_stock_instructions(inst, my_asm, &prog_size) == 84)
        return 84;
    header.prog_size = my_htonl(prog_size);
    fwrite(&header, sizeof(header_t), 1, cor_file);
    return 0;
}

int create_cor_file(asm_t *my_asm)
{
    FILE *cor_file = NULL;
    char *tmp = NULL;
    char *extension = NULL;

    tmp = malloc(my_strlen(my_asm->filename) + 1);
    my_strcpy(tmp, my_asm->filename);
    extension = my_strchr(tmp, '.');
    my_strcpy(extension, ".cor");
    cor_file = fopen(tmp, "wb");
    if (write_header(cor_file, my_asm) == 84)
        return 84;
    write_instructions(cor_file, my_asm);
    fclose(cor_file);
    free(tmp);
    return 0;
}
