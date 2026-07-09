/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** server_command
*/

#ifndef SERVER_COMMAND_H
    #define SERVER_COMMAND_H

    #include "server.h"
    #include "client.h"

/*@brief
 * Structure representing a command in the Zappy server.
 * It contains a function pointer to get the delay of the command,
 * a function pointer to run the command, and an integer for the delay.
 *
 * The `get_delay` function returns the delay for the command,
 * while the `run` function executes the command
*/
typedef struct serv_command_s {
    int (*get_delay)(struct serv_command_s *self);
    bool (*run)(server_t *server, client_t *client,
        char **params);
    bool (*params_check)(struct serv_command_s *cmd, client_t *client,
        char **params);
    int delay;
    int params_count;
} serv_command_t;

// struct representing a delta in the x and y directions
typedef struct {
    int dx;
    int dy;
} delta_t;

typedef void (*move_func_t)(player_t *player, size_t width, size_t height);
// Fonction partagée
int get_delay_generic(serv_command_t *self);
bool check_param_amount(serv_command_t *cmd, client_t *client,
    char **command_content);

    #define FORWARD_DELAY 7
    #define RIGHT_DELAY 7
    #define LEFT_DELAY 7
    #define LOOK_DELAY 7
    #define INVENTORY_DELAY 1
    #define BROADCAST_DELAY 7
    #define CONNECT_NBR_DELAY 0
    #define FORK_DELAY 42
    #define EJECT_DELAY 7
    #define TAKE_DELAY 7
    #define SET_DELAY 7
    #define INCANTATION_DELAY 300
    #define START_INCANTATION_DELAY 0

// Commandes spécifiques
serv_command_t *get_broadcast_command(void);
serv_command_t *get_inventory_command(void);
serv_command_t *get_look_command(void);
serv_command_t *get_connect_nbr_command(void);
serv_command_t *get_fork_command(void);
serv_command_t *get_forward_command(void);
serv_command_t *get_right_command(void);
serv_command_t *get_left_command(void);
serv_command_t *get_take_command(void);
serv_command_t *get_set_command(void);
serv_command_t *get_eject_command(void);
serv_command_t *get_incantation_command(void);

extern serv_command_t *(*serv_commands[])(void);
extern const char *serv_commands_names[];

serv_command_t *select_serv_command(const char *command);

#endif
