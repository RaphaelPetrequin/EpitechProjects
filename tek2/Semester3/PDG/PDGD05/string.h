/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** string.h
*/

#ifndef STRING_H
    #define STRING_H

    #include <string.h>
    #include <stdlib.h>

typedef struct string_t {
    char *str;
    void (*init)(struct string_t *this, const char *s);
    void (*destroy)(struct string_t *this);
    void (*assign_s)(struct string_t *this, const struct string_t *str);
    void (*assign_c)(struct string_t *this, const char *s);
    void (*append_s)(struct string_t *this, const struct string_t *ap);
    void (*append_c)(struct string_t *this, const char *ap);
    char (*at)(const struct string_t *this, size_t pos);
    void (*clear)(struct string_t *this);
    int (*length)(const struct string_t *this);
    int (*compare_s)(const struct string_t *this, const struct string_t *str);
    int (*compare_c)(const struct string_t *this, const char *str);
    size_t (*copy)(const struct string_t *this, char *s, size_t n,
        size_t pos);
    const char *(*c_str)(const struct string_t *this);
    int (*empty)(const struct string_t *this);
    int (*find_s)(const struct string_t *this,
        const struct string_t *str, size_t pos);
    int (*find_c)(const struct string_t *this, const char *str, size_t pos);
    void (*insert_s)(struct string_t *this, size_t pos,
        const struct string_t *str);
    void (*insert_c)(struct string_t *this, size_t pos, const char *str);
    int (*to_int)(const struct string_t *this);
    struct string_t **(*split_s)(const struct string_t *this, char separator);
    char **(*split_c)(const struct string_t *this, char separator);
    void (*print)(const struct string_t *this);
    void (*join_c)(struct string_t *this, char delim,
        const char *const *array);
    void (*join_s)(struct string_t *this, char delim,
        const struct string_t *const *array);
    struct string_t *(*substr)(const struct string_t *this, int offset,
        int length);

} string_t;

void string_init(string_t *this, const char *s);
void string_destroy(string_t *this);
void assign_s(string_t *this, const string_t *str);
void assign_c(string_t *this, const char *s);
void append_s(string_t *this, const string_t *ap);
void append_c(string_t *this, const char *ap);
char string_at(const string_t *this, size_t pos);
void clear(string_t *this);
int length(const string_t *this);
int compare_s(const string_t *this, const string_t *str);
int compare_c(const string_t *this, const char *str);
size_t copy(const string_t *this, char *s, size_t n, size_t pos);
const char *c_str(const string_t *this);
int empty(const string_t *this);
int find_s(const string_t *this, const string_t *str, size_t pos);
int find_c(const string_t *this, const char *str, size_t pos);
void insert_s(string_t *this, size_t pos, const string_t *str);
void insert_c(string_t *this, size_t pos, const char *str);
int to_int(const string_t *this);
string_t **split_s(const string_t *this, char separator);
char **split_c(const string_t *this, char separator);
void print(const string_t *this);
void join_c(string_t *this, char delim, const char *const *array);
void join_s(string_t *this, char delim, const string_t *const *array);
string_t *substr(const string_t *this, int offset, int length);

#endif // STRING_H
