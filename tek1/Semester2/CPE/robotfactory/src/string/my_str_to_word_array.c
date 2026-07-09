/*
** EPITECH PROJECT, 2024
** Epitech
** File description:
** my_str_to_word_array
*/

#include "robot.h"
#include "my_stdlib.h"
#include "my_string.h"

static int check_not_null(void *ptr, const char *msg)
{
    if (ptr == NULL) {
        my_error(msg);
        return 0;
    }
    return 1;
}

static int check_non_negative(int value, const char *msg)
{
    if (value < 0) {
        my_error(msg);
        return 0;
    }
    return 1;
}

static int count_words(const char *str)
{
    int count = 0;
    int in_word = 0;

    if (!str)
        return 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if ((str[i] == ' ' || str[i] == '\t') && in_word)
            in_word = 0;
        if (str[i] != ' ' && str[i] != '\t' && !in_word) {
            in_word = 1;
            count++;
        }
    }
    return count;
}

static void extract_word(const char *str, char **words,
    int *word_idx, int word_len)
{
    if (!check_not_null(words, "words is NULL\n") ||
        !check_not_null(word_idx, "word_idx is NULL\n") ||
        !check_not_null((void *)str, "str is NULL\n") ||
        !check_non_negative(word_len, "word_len is negative\n")) {
        return;
    }
    if (word_len > 0) {
        words[*word_idx] = my_strndup(str, word_len);
        if (words[*word_idx] == NULL) {
            my_error("my_strndup failed\n");
            return;
        }
        (*word_idx)++;
    }
}

static void convert_word_to_array(str_temp_t *tmp, int i,
    char **words, const char *str)
{
    if ((str[i] == '\n' || str[i] == '\t') && tmp->in) {
        tmp->word_len = i - tmp->start;
        if (tmp->word_idx < tmp->num_words)
            extract_word(str + tmp->start, words, &tmp->word_idx,
                tmp->word_len);
        tmp->in = 0;
    }
    if (str[i] != '\n' && str[i] != '\t' && !tmp->in) {
        tmp->start = i;
        tmp->in = 1;
    }
}

static void it_is_a_word(const char *str, str_temp_t *tmp, int start,
    char **words)
{
    tmp->word_len = my_strlen(str) - start;
    if (tmp->word_idx < tmp->num_words) {
        extract_word(str + start, words, &tmp->word_idx, tmp->word_len);
    }
}

static char **str_to_word_array(const char *str, char **words,
    int start, int in)
{
    str_temp_t tmp = {0};

    tmp.num_words = count_words(str);
    tmp.start = start;
    tmp.in = in;
    if (!check_not_null(words, "words is NULL\n")
        || !check_not_null((void *)str, "str is NULL\n"))
        return NULL;
    for (int i = 0; str[i] != '\0'; i++) {
        convert_word_to_array(&tmp, i, words, str);
    }
    start = tmp.start;
    in = tmp.in;
    if (in) {
        it_is_a_word(str, &tmp, start, words);
    }
    words[tmp.word_idx] = NULL;
    return words;
}

char **my_str_to_word_array(const char *str)
{
    int num_words = count_words(str);
    char **words = malloc((num_words + 1) * sizeof(char *));
    int start = 0;
    int in_word = 0;

    if (!check_not_null((void *)str, "str is NULL\n")
        || !check_not_null(words, "words is NULL\n")) {
        return NULL;
    }
    return str_to_word_array(str, words, start, in_word);
}
