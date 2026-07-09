/*
** EPITECH PROJECT, 2024
** robot
** File description:
** read_file
*/

#include "robot.h"
#include "my_string.h"
#include "my_stdlib.h"
#include "my_stdio.h"

int read_file(FILE *file, long file_size, asm_t *my_asm)
{
    char *content = (char *)malloc(file_size + 1);
    long bytes_read = 0;

    if (content == NULL) {
        fclose(file);
        return 84;
    }
    bytes_read = fread(content, 1, file_size, file);
    if (bytes_read != file_size) {
        fclose(file);
        free(content);
        return 84;
    }
    content[file_size] = '\0';
    my_asm->cache = my_str_to_word_array(content);
    free(content);
    fclose(file);
    return remove_comment(my_asm);
}
