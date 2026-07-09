/*
** EPITECH PROJECT, 2024
** robot
** File description:
** parse_arguments
*/

#include "robot.h"
#include "my_stdio.h"
#include "my_string.h"
#include "my_stdlib.h"

int usage(void)
{
    my_printf("USAGE\n./asm file_name[.s]\nDESCRIPTION\n");
    my_printf("file_name file in assembly language to be converted ");
    my_printf("file_name.cor, an executabe in the Virtual Machine.\n");
    return 0;
}

static asm_t *init_asm(void)
{
    asm_t *my_asm = malloc(sizeof(asm_t));

    my_asm->cache = NULL;
    my_asm->filename = NULL;
    return my_asm;
}

FILE *open_file(const char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
        return NULL;
    return file;
}

int what_in_file(const char *filename)
{
    FILE *file = open_file(filename);
    asm_t *my_asm = init_asm();
    long file_size = 0;
    struct stat st;

    if (file == NULL)
        return 84;
    fseek(file, 0, SEEK_END);
    stat(filename, &st);
    file_size = st.st_size;
    fseek(file, 0, SEEK_SET);
    if (file_size == 0) {
        fclose(file);
        return 84;
    }
    my_asm->filename = my_strdup((char *)filename);
    return read_file(file, file_size, my_asm);
}

int try_file(const char *filename)
{
    struct stat st;
    char *extension = NULL;

    if (stat(filename, &st) != 0)
        return 84;
    extension = my_strchr(filename, '.');
    if (!extension || my_strcmp(extension, ".s") != 0)
        return 84;
    return what_in_file(filename);
}

int parse_arguments(int argc, char **argv)
{
    if (argc == 2 && my_strcmp(argv[1], "-h") == 0)
        return usage();
    if (argc != 2)
        return 84;
    if (argc == 2)
        return try_file(argv[1]);
    return 0;
}
