/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-robotfactory-leo.quinzler
** File description:
** parse_instructions
*/

#include "robot.h"
#include "my_string.h"
#include "../../op/op.h"

char *my_cleanstr(char *line)
{
    int i = 0;
    int j = 0;

    while (line[i] == ' ' || line[i] == '\t') {
        i++;
    }
    for (; line[i] != '\n' && line[i] != '\0'; i++) {
        if (line[i] == '\t')
            line[i] = ' ';
        line[j] = line[i];
        j++;
    }
    line[j] = '\0';
    j--;
    while (j >= 0 && line[j] == ' ') {
        line[j] = '\0';
        j--;
    }
    return line;
}

int op_exist(char *str)
{
    int i = 0;

    str = my_cleanstr(str);
    while (str[i] != ' ' && str[i] != '\0') {
        if (str[i] == ':')
            return 0;
        i++;
    }
    if (str[i] == ' ')
        str[i] = '\0';
    for (int j = 0; op_tab[j].nbr_cycles != 0; j++) {
        if (my_strcmp(str, op_tab[j].mnemonique) == 0)
            return 0;
    }
    return 84;
}

int handle_op(char *str)
{
    char *tmp = my_strdup(str);

    if (op_exist(tmp) == 84) {
        free(tmp);
        return 84;
    }
    free(tmp);
    return 0;
}

int check_instructions(asm_t *my_asm)
{
    for (int i = 0; my_asm->cache[i]; i++) {
        if (my_strstr(my_asm->cache[i], ".name") != NULL
        || my_strstr(my_asm->cache[i], ".comment") != NULL
        || my_strlen(my_asm->cache[i]) == 0)
            continue;
        if (handle_op(my_asm->cache[i]) == 84)
            return 84;
    }
    return create_cor_file(my_asm);
}
