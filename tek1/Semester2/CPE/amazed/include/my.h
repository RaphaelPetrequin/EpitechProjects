/*
** EPITECH PROJECT, 2023
** my.h
** File description:
** mine
*/

#ifndef MY_H
    #define MY_H
    #include <stdlib.h>
    #include <unistd.h>
    #include <stdio.h>
    #include <string.h>
    #include <stdbool.h>
    #include <fcntl.h>
    #include <ncurses.h>
    #include <sys/types.h>
    #include <sys/stat.h>
    #include <sys/wait.h>

// enum servant à identifier l'état de la room (vérification start/end)

typedef enum state_e {
    NONE,
    START,
    END
} state_t;

// Liste chaînée servant à stocker une par une les lignes
// du fichier à parser

typedef struct input_s {
    char *line;
    struct input_s *next;
} input_t;

// Node contenant le nom de la room, ses coordonnées,
// et une liste chaînée contenant les rooms avec laquelle elle est connectée

typedef struct node_s {
    char *name;
    int weight;
    int posx;
    int posy;
    int occupied;
    int id_robot;
    struct link_s *connect;
} node_t;

// Liste chaînée contenant toutes les rooms

typedef struct link_s {
    node_t *node;
    struct link_s *next;
    struct link_s *prev;
} link_t;

// Structure concernant les informations nécessaires à l'algorithme

typedef struct path_s {
    int weight;
    link_t *way;
    struct path_s *next;
} path_t;

// Structure générale

typedef struct context_s {
    input_t *input;
    link_t *links;
    link_t *tmpath;
    int robots;
    char *start;
    char *end;
    path_t *paths;
} context_t;

typedef struct poubelle {
    int cmp;
    int start;
    int end;
    int link;
    int tunnels;
    int moves;
    int number;
} trash_t;

void my_putchar(char c);
int my_put_nbr(int nb);
int my_putstr(char const *str);
int my_getnbr(char const *str);
int my_strlen(char const *str);
char *my_strdup(char const *src);
int my_strcmp(char const *s1, char const *s2);
int my_strncmp(char const *s1, char const *s2, int n);
char **my_str_to_array(char *str, char del);
char *my_cleanstr(char *str, char *sep);
void charswap(char *a, char *b);
char *my_revstr(char *str);
char *my_strcpy(char *dest, char const *src);
char *my_strcat(char *s1, char *s2);
int my_printf(const char *format, ...);
char **my_str_to_array(char *str, char del);
int disp_list(input_t **data);
void add_node(input_t **list, char *data);
int parse_file(context_t *ctxt);
int pathfinding(context_t *ctxt);
int handle_end(input_t *tmp, context_t *ctxt, int *nb_end);
int handle_start(input_t *tmp, context_t *ctxt, int *nb_start);
int handle_nb_robots(input_t *tmp, context_t *ctxt, int *cpt);
char **my_str_to_word_array_condition(char *str, char *condition);
node_t *init_node(char *name, int posx, int posy);
void add_node_to_link(link_t **list, node_t *node);
int delete_in_list(link_t **begin, char const *ref, int (*comp)());
char **fill_array(char **tab, char **array);
int name_position(char **tab);
int number_of_element(char *str);
char **fill_tab(char **tab, input_t *tmp_scd);
int size_tab(input_t *head, input_t *tmp_scd);
int handle_tunnels(context_t *ctxt);
int error_handling(context_t *ctxt);
int handling_links(int cmp, int i, char **tab, context_t *ctxt);
int handling_number(int i, int cmp, char **tab, char **array);
int error_handling_two(char **tab, char **array,
    trash_t *poubelle, context_t *ctxt);
void handle_moves(context_t *ctxt);
link_t *find_the_node(link_t **links, char *ref);
#endif
