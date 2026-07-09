/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-robotfactory-leo.quinzler
** File description:
** format_file
*/

#include "robot.h"
#include "my_stdio.h"
#include "my_stdlib.h"
#include "my_string.h"

bool where_is_char_name(char *str, char c)
{
    bool found1 = false;
    bool found2 = false;
    size_t i = 0;
    int cpt = 0;

    for (; i < my_strlen(str); i++)
        if (str[i] == c) {
            found1 = true;
            break;
        }
    for (i = i + 1; i < my_strlen(str); i++) {
        if (str[i] == c) {
            found2 = true;
            break;
        }
        cpt++;
    }
    if (found1 && found2 && (cpt < PROG_NAME_LENGTH))
        return true;
    return false;
}

bool where_is_char_comment(char *str, char c)
{
    bool found1 = false;
    bool found2 = false;
    int cpt = 0;
    size_t i = 0;

    for (; i < my_strlen(str); i++)
        if (str[i] == c) {
            found1 = true;
            break;
        }
    for (i = i + 1; i < my_strlen(str); i++) {
        if (str[i] == c) {
            found2 = true;
            break;
        }
        cpt++;
    }
    if (found1 && found2 && (cpt < COMMENT_LENGTH))
        return true;
    return false;
}

static void is_name_correct(asm_t *my_asm, bool *name_found,
    int *name_index, int i)
{
    if (!*name_found && my_strstr(my_asm->cache[i], ".name")) {
        if (where_is_char_name(my_asm->cache[i], '\"')) {
            *name_index = i;
            *name_found = true;
        }
    }
}

static void is_comment_correct(asm_t *my_asm, bool *comment_found,
    int *comment_index, int i)
{
    if (!*comment_found && my_strstr(my_asm->cache[i], ".comment")) {
        if (where_is_char_comment(my_asm->cache[i], '\"')) {
            *comment_index = i;
            *comment_found = true;
        }
    }
}

int check_format(asm_t *my_asm)
{
    int name_index = -1;
    int comment_index = -1;
    bool name_found = false;
    bool comment_found = false;

    for (int i = 0; my_asm->cache[i]; i++) {
        is_name_correct(my_asm, &name_found, &name_index, i);
        is_comment_correct(my_asm, &comment_found, &comment_index, i);
    }
    if (!name_found || !comment_found)
        return 84;
    if (name_index > comment_index)
        return 84;
    return check_instructions(my_asm);
}

bool multiple_names_or_comments(asm_t *my_asm)
{
    int cpt_name = 0;
    int cpt_comment = 0;

    for (int i = 0; my_asm->cache[i]; i++) {
        if (my_strstr(my_asm->cache[i], ".name") != NULL)
            cpt_name++;
        if (my_strstr(my_asm->cache[i], ".comment") != NULL)
            cpt_comment++;
    }
    if (cpt_name != 1 || cpt_comment != 1)
        return true;
    return false;
}

int remove_comment(asm_t *my_asm)
{
    char c;

    for (int i = 0; my_asm->cache[i]; i++) {
        for (int j = 0; my_asm->cache[i][j] != '\0'; j++) {
            c = my_asm->cache[i][j];
            my_asm->cache[i][j] = (my_asm->cache[i][j] == '#') ? '\0' : c;
        }
    }
    if (multiple_names_or_comments(my_asm))
        return 84;
    return check_format(my_asm);
}
