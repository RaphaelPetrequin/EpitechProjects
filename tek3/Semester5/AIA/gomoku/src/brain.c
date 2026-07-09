#include "brain.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_MINIMAX_DEPTH 5

/**
 * @brief Remove leading and trailing whitespace from a mutable line.
 *
 * Operates in place by returning the trimmed start pointer and inserting a null
 * terminator after the last non-space character.
 *
 * @param line Buffer to trim.
 * @return Pointer to the first non-space character within @p line, or NULL.
 */
static char *trim_line(char *line)
{
    if (!line)
    {
        return NULL;
    }

    char *start = line;

    while (*start && isspace((unsigned char)*start))
    {
        start++;
    }

    char *end = start + strlen(start);

    while (end > start && isspace((unsigned char)end[-1]))
    {
        --end;
    }

    *end = '\0';

    return start;
}

/**
 * @brief Print a MESSAGE line to stdout for the referee.
 *
 * Adds the protocol prefix and flushes the stream immediately.
 *
 * @param text Message body to send; ignored when empty.
 */
static void log_message(const char *text)
{
    if (text && *text)
    {
        printf("MESSAGE %s\n", text);
        fflush(stdout);
    }
}

/**
 * @brief Emit an ERROR response on stdout.
 *
 * Used to inform the game manager that an instruction could not be handled.
 *
 * @param message Optional explanation string.
 */
static void respond_error(const char *message)
{
    if (message)
    {
        printf("ERROR %s\n", message);
    }
    else
    {
        printf("ERROR\n");
    }
    fflush(stdout);
}

/**
 * @brief Emit an UNKNOWN response when a command is not recognized.
 *
 * @param message Optional context string for debugging.
 */
static void respond_unknown(const char *message)
{
    if (message)
    {
        printf("UNKNOWN %s\n", message);
    }
    else
    {
        printf("UNKNOWN\n");
    }
    fflush(stdout);
}

/**
 * @brief Output a move coordinates pair to stdout following protocol.
 *
 * @param x Column index to send.
 * @param y Row index to send.
 */
static void send_move(int x, int y)
{
    printf("%d,%d\n", x, y);
    fflush(stdout);
}

/**
 * @brief Choose and play the AI's turn using minimax with fallback.
 *
 * Attempts to compute a minimax move and falls back to a random placement when
 * necessary, updating the board and notifying the referee.
 *
 * @param brain Brain context containing the board state.
 */
static void play_turn(brain_t *brain)
{
    int move_x = 0;
    int move_y = 0;

    if (!board_select_minimax_move(&brain->board, DEFAULT_MINIMAX_DEPTH, &move_x, &move_y)
        && !board_select_random_move(&brain->board, &move_x, &move_y))
    {
        respond_error("No valid moves");
        return;
    }

    board_place_stone(&brain->board, move_x, move_y, CELL_ME);
    send_move(move_x, move_y);
}

/**
 * @brief Process the START command and resize the board accordingly.
 *
 * Parses the board size from the input arguments and prints OK on success or an
 * ERROR message otherwise.
 *
 * @param brain Brain instance to configure.
 * @param args Line containing the size argument.
 */
static void handle_start(brain_t *brain, const char *args)
{
    int size = 0;

    if (sscanf(args, "%d", &size) != 1)
    {
        respond_error("Cannot read board size");
        return;
    }

    if (!board_resize(&brain->board, size))
    {
        respond_error("Unsupported board size");
        return;
    }
    printf("OK\n");
    fflush(stdout);
}

/**
 * @brief Handle a TURN command describing the opponent's last move.
 *
 * Validates coordinates, applies the opponent stone, and immediately triggers
 * our response move.
 *
 * @param brain Brain context containing the board state.
 * @param args Argument string with "x,y".
 */
static void handle_turn(brain_t *brain, const char *args)
{
    if (brain->board.size == 0)
    {
        respond_error("Board not initialized");
        return;
    }

    int x = -1;
    int y = -1;

    if (sscanf(args, "%d , %d", &x, &y) != 2)
    {
        respond_error("Cannot parse TURN");
        return;
    }
    if (!board_place_stone(&brain->board, x, y, CELL_OPPONENT))
    {
        log_message("Received TURN with occupied or invalid coordinates");
    }

    play_turn(brain);
}

/**
 * @brief React to a BEGIN command when the AI starts first.
 *
 * Ensures the board is initialized before selecting and sending the opening
 * move.
 *
 * @param brain Brain context owning the board.
 */
static void handle_begin(brain_t *brain)
{
    if (brain->board.size == 0)
    {
        respond_error("BEGIN before START");
        return;
    }

    play_turn(brain);
}

/**
 * @brief Apply a BOARD section entry to the in-memory board.
 *
 * Translates the numeric value to the internal cell representation and writes
 * it if the coordinates are valid.
 *
 * @param brain Brain context providing the target board.
 * @param x Column described in the BOARD entry.
 * @param y Row described in the BOARD entry.
 * @param value Raw cell value (0 empty, 1 AI, 2 opponent).
 */
static void apply_board_entry(brain_t *brain, int x, int y, int value)
{
    int stone = CELL_SPECIAL;

    if (value == 1)
    {
        stone = CELL_ME;
    }
    else if (value == 2)
    {
        stone = CELL_OPPONENT;
    }
    if (!board_place_stone(&brain->board, x, y, stone))
    {
        log_message("Ignored invalid BOARD entry");
    }
}

/**
 * @brief Parse multiple BOARD entries until DONE is encountered.
 *
 * Reads lines from @p stream, applies each entry, and stops when DONE is
 * received or EOF occurs.
 *
 * @param brain Brain context receiving the board state.
 * @param stream Input stream to read from (usually stdin).
 * @return 1 when the DONE terminator is found, 0 on EOF before DONE.
 */
static int handle_board_section(brain_t *brain, FILE *stream)
{
    char buffer[INPUT_BUFFER_SIZE];

    while (fgets(buffer, sizeof(buffer), stream))
    {
        char *line = trim_line(buffer);

        if (!line || !*line)
        {
            continue;
        }

        if (strcmp(line, "DONE") == 0)
        {
            return 1;
        }

        int x = 0;
        int y = 0;
        int value = 0;

        if (sscanf(line, "%d , %d , %d", &x, &y, &value) == 3)
        {
            apply_board_entry(brain, x, y, value);
        } else
        {
            log_message("Failed to parse BOARD line");
        }
    }

    return 0;
}

/**
 * @brief Handle the BOARD command that transmits a full board snapshot.
 *
 * Clears the current board (if initialized), ingests the BOARD section, and
 * plays immediately once the new state arrives.
 *
 * @param brain Brain context to update.
 * @param stream Input stream to read BOARD lines from.
 */
static void handle_board_command(brain_t *brain, FILE *stream)
{
    if (brain->board.size == 0)
    {
        respond_error("BOARD before START");
    }
    else
    {
        board_clear(&brain->board);
    }

    if (!handle_board_section(brain, stream))
    {
        respond_error("Unexpected end of BOARD data");
        return;
    }

    if (brain->board.size == 0)
    {
        return;
    }

    play_turn(brain);
}

/**
 * @brief Update engine metadata based on INFO command arguments.
 *
 * Parses a key/value pair and stores the numeric information in brain->info.
 *
 * @param brain Brain context containing the info structure.
 * @param args Command suffix containing the key/value pair.
 */
static void handle_info(brain_t *brain, const char *args)
{
    if (!args || !*args)
    {
        return;
    }

    char key[64] = {0};
    int consumed = 0;

    if (sscanf(args, "%63s%n", key, &consumed) != 1)
    {
        return;
    }

    const char *value = args + consumed;

    while (*value && isspace((unsigned char)*value))
    {
        value++;
    }

    if (*value == '\0')
    {
        return;
    }

    info_update(&brain->info, key, value);
}

/**
 * @brief Respond to ABOUT queries with engine metadata.
 */
static void handle_about(void)
{
    printf("name=\"pbrain-bootstrap\", version=\"0.1\", author=\"Codex\"\n");
    fflush(stdout);
}

/**
 * @brief Initialize the brain context and its components.
 *
 * @param brain Brain instance to set up.
 */
void brain_init(brain_t *brain)
{
    if (!brain)
    {
        return;
    }

    board_init(&brain->board);
    info_reset(&brain->info);
}

/**
 * @brief Release resources owned by the brain context.
 *
 * @param brain Brain instance to clean up.
 */
void brain_cleanup(brain_t *brain)
{
    if (!brain)
    {
        return;
    }

    board_cleanup(&brain->board);
}

/**
 * @brief Process a single input line from the referee.
 *
 * Determines which protocol command is present and dispatches to the
 * appropriate handler, optionally reading additional input from @p stream.
 *
 * @param brain Brain context to operate on.
 * @param line Buffer containing the raw command (modifiable).
 * @param stream Stream for subsequent reads (typically stdin).
 * @return 1 to continue processing, 0 when the END command is received or
 *         validation fails.
 */
int brain_handle_command(brain_t *brain, char *line, FILE *stream)
{
    if (!brain || !line)
    {
        return 0;
    }

    char *trimmed = trim_line(line);

    if (!trimmed || *trimmed == '\0')
    {
        return 1;
    }

    if (strncmp(trimmed, "START", 5) == 0)
    {
        handle_start(brain, trimmed + 5);
    }
    else if (strncmp(trimmed, "TURN", 4) == 0)
    {
        handle_turn(brain, trimmed + 4);
    }
    else if (strcmp(trimmed, "BEGIN") == 0)
    {
        handle_begin(brain);
    }
    else if (strcmp(trimmed, "BOARD") == 0)
    {
        handle_board_command(brain, stream);
    }
    else if (strncmp(trimmed, "INFO", 4) == 0)
    {
        handle_info(brain, trimmed + 4);
    }
    else if (strcmp(trimmed, "END") == 0)
    {
        return 0;
    }
    else if (strcmp(trimmed, "ABOUT") == 0)
    {
        handle_about();
    }
    else
    {
        respond_unknown("Command not implemented");
    }

    return 1;
}
