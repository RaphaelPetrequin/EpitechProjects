#include "board.h"

#include <limits.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define WIN_SCORE 1000000
#define MAX_CANDIDATE_MOVES 48 // hard cap on how many moves we keep after scoring
#define NEIGHBOR_RADIUS 2 // number of non-critical moves that share the same 3×3 neighborhood pattern
#define MAX_MOVES_PER_PATTERN 2 // tune MAX_MOVES_PER_PATTERN if pruning proves too aggressive
#define PATTERN_KEY_COUNT 65536u // size of the lookup array used during pattern filtering

#define TRANSPOSITION_TABLE_BITS 18
#define TRANSPOSITION_TABLE_SIZE (1 << TRANSPOSITION_TABLE_BITS)
#define TRANSPOSITION_TABLE_MASK (TRANSPOSITION_TABLE_SIZE - 1)
#define TRANSPOSITION_MUTEX_BITS 5
#define TRANSPOSITION_MUTEX_COUNT (1 << TRANSPOSITION_MUTEX_BITS)
#define TRANSPOSITION_MUTEX_MASK (TRANSPOSITION_MUTEX_COUNT - 1)

typedef struct
{
    int x;
    int y;
    int score;
} move_t;

typedef struct
{
    const board_t *board;
    const move_t *moves;
    int move_count;
    int depth;
    int thread_index;
    int thread_count;
    int beta;
    int *shared_alpha;
    int *shared_best_score;
    int *shared_best_index;
    move_t *shared_best_move;
    pthread_mutex_t *shared_mutex;
    int *buffer;
    size_t copy_bytes;
} minimax_thread_data_t;

typedef enum
{
    TT_FLAG_EMPTY = 0,
    TT_FLAG_EXACT = 1,
    TT_FLAG_LOWERBOUND = 2,
    TT_FLAG_UPPERBOUND = 3
} transposition_flag_t;

typedef struct
{
    uint64_t key;
    int value;
    int depth;
    unsigned char flag;
} transposition_entry_t;

static uint64_t zobrist_table[MAX_BOARD_SIZE * MAX_BOARD_SIZE][2];
static uint64_t zobrist_size_table[MAX_BOARD_SIZE + 1];
static int zobrist_ready = 0;
static transposition_entry_t transposition_table[TRANSPOSITION_TABLE_SIZE];
static pthread_mutex_t transposition_mutexes[TRANSPOSITION_MUTEX_COUNT];
static int transposition_mutexes_ready = 0;

static void ensure_search_helpers_ready(void);
static void board_apply_move_internal(board_t *board, int index, int stone);
static void board_remove_move_internal(board_t *board, int index, int stone);
static int transposition_lookup(uint64_t key, int depth, int alpha, int beta, int *out_value);
static void transposition_store(uint64_t key, int depth, int value, transposition_flag_t flag);
static void *minimax_thread_worker(void *arg);
static int evaluate_board(const board_t *board);
static void sort_moves(move_t *moves, int count);
static int score_sequence(int length, int open_ends);
static int score_move(const board_t *board, int x, int y);
static int board_has_five(const board_t *board, int player);
static int board_get_cell(const board_t *board, int x, int y);
static int is_critical_move(const board_t *board, int x, int y);
static int has_neighbor(const board_t *board, int x, int y, int distance);
static unsigned int encode_local_pattern(const board_t *board, int x, int y);
static int move_completes_five(const board_t *board, int x, int y, int player);
static int weed_redundant_moves(const board_t *board, move_t *moves, int count);
static int evaluate_move_potential(const board_t *board, int x, int y, int player);
static int collect_candidate_moves(const board_t *board, move_t *moves, int max_moves);
static void insert_candidate(move_t *moves, int *count, int max_moves, int x, int y, int score);
static int evaluate_root_move(board_t *board, const move_t *move, int depth, int alpha, int beta);
static int find_best_move_single_thread(board_t *board, const move_t *moves, int move_count, int depth, int *out_x, int *out_y);
static int minimax(board_t *board, int depth, int max_depth, int maximizing, int alpha, int beta, int last_x, int last_y, int last_player);
static int run_parallel_root_search(const board_t *board, const move_t *moves, int move_count, int depth, int thread_count, int *out_x, int *out_y);

static uint64_t zobrist_next(uint64_t *state)
{
    uint64_t z = (*state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

static void initialize_zobrist_table(void)
{
    if (zobrist_ready)
    {
        return;
    }

    uint64_t seed = 0x7f4a7c159e3779b9ULL;

    for (int i = 0; i < MAX_BOARD_SIZE * MAX_BOARD_SIZE; ++i)
    {
        zobrist_table[i][0] = zobrist_next(&seed);
        zobrist_table[i][1] = zobrist_next(&seed);
    }

    zobrist_size_table[0] = 0;

    for (int i = 1; i <= MAX_BOARD_SIZE; ++i)
    {
        zobrist_size_table[i] = zobrist_next(&seed);
    }

    zobrist_ready = 1;
}

static void initialize_transposition_mutexes(void)
{
    if (transposition_mutexes_ready)
    {
        return;
    }

    for (int i = 0; i < TRANSPOSITION_MUTEX_COUNT; ++i)
    {
        pthread_mutex_init(&transposition_mutexes[i], NULL);
    }

    transposition_mutexes_ready = 1;
}

static void ensure_search_helpers_ready(void)
{
    initialize_zobrist_table();
    initialize_transposition_mutexes();
}

static inline void board_hash_toggle(board_t *board, int index, int value)
{
    if (!board || index < 0 || !zobrist_ready)
    {
        return;
    }

    if (value == CELL_ME)
    {
        board->zobrist_hash ^= zobrist_table[index][0];
    }
    else if (value == CELL_OPPONENT)
    {
        board->zobrist_hash ^= zobrist_table[index][1];
    }
}

static void board_apply_move_internal(board_t *board, int index, int stone)
{
    if (!board || !board->cells || index < 0 || (stone != CELL_ME && stone != CELL_OPPONENT))
    {
        return;
    }

    board->cells[index] = stone;
    board_hash_toggle(board, index, stone);
}

static void board_remove_move_internal(board_t *board, int index, int stone)
{
    if (!board || !board->cells || index < 0 || (stone != CELL_ME && stone != CELL_OPPONENT))
    {
        return;
    }

    board_hash_toggle(board, index, stone);
    board->cells[index] = CELL_EMPTY;
}

static inline size_t transposition_index(uint64_t key)
{
    return (size_t)(key & TRANSPOSITION_TABLE_MASK);
}

static inline pthread_mutex_t *transposition_mutex_for(uint64_t key)
{
    return &transposition_mutexes[key & TRANSPOSITION_MUTEX_MASK];
}

static int transposition_lookup(uint64_t key, int depth, int alpha, int beta, int *out_value)
{
    if (!transposition_mutexes_ready)
    {
        return 0;
    }

    const size_t index = transposition_index(key);
    pthread_mutex_t *mutex = transposition_mutex_for(key);
    pthread_mutex_lock(mutex);
    transposition_entry_t entry = transposition_table[index];
    pthread_mutex_unlock(mutex);

    if (entry.flag == TT_FLAG_EMPTY || entry.key != key || entry.depth < depth)
    {
        return 0;
    }

    if (entry.flag == TT_FLAG_EXACT)
    {
        *out_value = entry.value;
        return 1;
    }

    if (entry.flag == TT_FLAG_LOWERBOUND && entry.value >= beta)
    {
        *out_value = entry.value;
        return 1;
    }

    if (entry.flag == TT_FLAG_UPPERBOUND && entry.value <= alpha)
    {
        *out_value = entry.value;
        return 1;
    }

    return 0;
}

static void transposition_store(uint64_t key, int depth, int value, transposition_flag_t flag)
{
    if (!transposition_mutexes_ready)
    {
        return;
    }

    const size_t index = transposition_index(key);
    pthread_mutex_t *mutex = transposition_mutex_for(key);
    pthread_mutex_lock(mutex);
    transposition_entry_t *entry = &transposition_table[index];

    if (entry->key == key && entry->depth > depth && entry->flag != TT_FLAG_EMPTY)
    {
        pthread_mutex_unlock(mutex);
        return;
    }

    entry->key = key;
    entry->depth = depth;
    entry->value = value;
    entry->flag = (unsigned char)flag;
    pthread_mutex_unlock(mutex);
}

/**
 * @brief Initialize a board_t instance to an empty state.
 *
 * Sets the board size and capacity to zero and clears the cell buffer pointer
 * so later resize or cleanup operations are safe.
 *
 * @param board Board structure to initialize.
 */
void board_init(board_t *board)
{
    if (!board)
    {
        return;
    }

    ensure_search_helpers_ready();
    board->size = 0;
    board->capacity = 0;
    board->cells = NULL;
    board->zobrist_hash = 0;
}

/**
 * @brief Release memory owned by a board_t.
 *
 * Frees the allocated cell buffer and resets bookkeeping fields so the board
 * structure can be reused or safely destroyed.
 *
 * @param board Board structure to clean up.
 */
void board_cleanup(board_t *board)
{
    if (!board)
    {
        return;
    }

    free(board->cells);

    board->cells = NULL;
    board->size = 0;
    board->capacity = 0;
    board->zobrist_hash = 0;
}

/**
 * @brief Allocate or clear the board to match the requested size.
 *
 * Creates a square grid of @p size by @p size cells, allocating memory if the
 * capacity changed or zeroing the existing buffer otherwise.
 *
 * @param board Board to resize.
 * @param size New edge length of the board.
 * @return 1 on success, 0 when arguments are invalid or allocation fails.
 */
int board_resize(board_t *board, int size)
{
    if (!board || size <= 0 || size > MAX_BOARD_SIZE)
    {
        return 0;
    }

    ensure_search_helpers_ready();
    const int needed = size * size;

    if (needed != board->capacity)
    {
        int *cells = calloc((size_t)needed, sizeof(int));

        if (!cells)
        {
            return 0;
        }

        free(board->cells);

        board->cells = cells;
        board->capacity = needed;
    }
    else
    {
        memset(board->cells, 0, (size_t)board->capacity * sizeof(int));
    }

    board->size = size;
    board->zobrist_hash = zobrist_size_table[size];

    return 1;
}

/**
 * @brief Reset all cells on the board to empty.
 *
 * Leaves the existing buffer allocated but clears its contents to prepare for a
 * new game or board state.
 *
 * @param board Board whose cells need to be cleared.
 */
void board_clear(board_t *board)
{
    if (!board || !board->cells)
    {
        return;
    }

    memset(board->cells, 0, (size_t)board->capacity * sizeof(int));
    if (board->size > 0)
    {
        board->zobrist_hash = zobrist_size_table[board->size];
    }
    else
    {
        board->zobrist_hash = 0;
    }
}

/**
 * @brief Check whether coordinates fall inside the playable grid.
 *
 * @param board Board providing bounds information.
 * @param x Column index to test.
 * @param y Row index to test.
 * @return 1 if the coordinates are valid on the current board, 0 otherwise.
 */
int board_inside(const board_t *board, int x, int y)
{
    return board && board->size > 0 && x >= 0 && y >= 0 && x < board->size && y < board->size;
}

/**
 * @brief Convert 2D board coordinates into a linear cell array index.
 *
 * @param board Board used to determine row stride.
 * @param x Column index.
 * @param y Row index.
 * @return Zero-based index into board->cells, or -1 when inputs are invalid.
 */
int board_cell_index(const board_t *board, int x, int y)
{
    if (!board || board->size <= 0)
    {
        return -1;
    }

    return y * board->size + x;
}

/**
 * @brief Safely read the cell value at the provided coordinates.
 *
 * Returns CELL_SPECIAL whenever the coordinates are outside the board or cannot
 * be resolved to a valid index.
 *
 * @param board Board to query.
 * @param x Column index.
 * @param y Row index.
 * @return Cell content, or CELL_SPECIAL when inaccessible.
 */
static int board_get_cell(const board_t *board, int x, int y)
{
    if (!board_inside(board, x, y))
    {
        return CELL_SPECIAL;
    }

    const int index = board_cell_index(board, x, y);

    if (index < 0)
    {
        return CELL_SPECIAL;
    }

    return board->cells[index];
}

/**
 * @brief Write a stone value to a cell if the coordinates are free.
 *
 * The stone is placed only when the indices are inside the board and the cell
 * currently contains CELL_EMPTY or already matches the requested value.
 *
 * @param board Board on which to place the stone.
 * @param x Column index.
 * @param y Row index.
 * @param value Stone to place (CELL_ME or CELL_OPPONENT).
 * @return 1 on success, 0 when placement is illegal.
 */
int board_place_stone(board_t *board, int x, int y, int value)
{
    if (!board_inside(board, x, y) || (value != CELL_ME && value != CELL_OPPONENT))
    {
        return 0;
    }

    const int index = board_cell_index(board, x, y);

    if (index < 0)
    {
        return 0;
    }

    if (board->cells[index] == value)
    {
        return 1;
    }

    if (board->cells[index] != CELL_EMPTY)
    {
        return 0;
    }

    board_apply_move_internal(board, index, value);
    return 1;
}

/**
 * @brief Choose a random empty cell, uniformly sampling across the board.
 *
 * Scans every cell, selecting one by reservoir sampling. The function is
 * deterministic for a given RNG seed.
 *
 * @param board Board to inspect.
 * @param out_x Output pointer receiving the chosen column.
 * @param out_y Output pointer receiving the chosen row.
 * @return 1 if an empty cell was found, 0 otherwise.
 */
int board_select_random_move(const board_t *board, int *out_x, int *out_y)
{
    if (!board || !board->cells || board->size <= 0 || !out_x || !out_y)
    {
        return 0;
    }

    int count = 0;
    int choice = -1;

    for (int y = 0; y < board->size; ++y)
    {
        for (int x = 0; x < board->size; ++x)
        {
            const int index = board_cell_index(board, x, y);

            if (index >= 0 && board->cells[index] == CELL_EMPTY)
            {
                ++count;

                if (rand() % count == 0)
                {
                    choice = index;
                }
            }
        }
    }

    if (choice < 0)
    {
        return 0;
    }

    *out_x = choice % board->size;
    *out_y = choice / board->size;

    return 1;
}

/**
 * @brief Determine whether every cell on the board is occupied.
 *
 * @param board Board to inspect.
 * @return 1 if no CELL_EMPTY tiles remain, 0 if there is at least one free cell
 *         or the board is not ready.
 */
int board_is_full(const board_t *board)
{
    if (!board || !board->cells || board->size <= 0)
    {
        return 1;
    }

    for (int i = 0; i < board->capacity; ++i)
    {
        if (board->cells[i] == CELL_EMPTY)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Check for five identical stones in a row starting at (x, y).
 *
 * Marches along the vector (dx, dy) and ensures that five consecutive cells
 * belong to @p player.
 *
 * @param board Current board state.
 * @param x Starting column.
 * @param y Starting row.
 * @param dx Step delta on the x axis.
 * @param dy Step delta on the y axis.
 * @param player Stone color to check for.
 * @return 1 when a five-in-a-row segment exists, 0 otherwise.
 */
static int board_has_five_from(const board_t *board, int x, int y, int dx, int dy, int player)
{
    for (int i = 0; i < 5; ++i)
    {
        if (!board_inside(board, x, y))
        {
            return 0;
        }

        const int index = board_cell_index(board, x, y);

        if (index < 0 || board->cells[index] != player)
        {
            return 0;
        }

        x += dx;
        y += dy;
    }

    return 1;
}

/**
 * @brief Detect whether a player has any five-in-a-row on the board.
 *
 * Searches all cells and directions to determine if @p player already has a
 * winning line.
 *
 * @param board Board to scan.
 * @param player Stone color to check.
 * @return 1 when the player has five in a row, 0 otherwise.
 */
static int board_has_five(const board_t *board, int player)
{
    if (!board || !board->cells)
    {
        return 0;
    }

    const int directions[4][2] = {
        {1, 0},
        {0, 1},
        {1, 1},
        {1, -1},
    };

    for (int y = 0; y < board->size; ++y)
    {
        for (int x = 0; x < board->size; ++x)
        {
            const int index = board_cell_index(board, x, y);

            if (index < 0 || board->cells[index] != player)
            {
                continue;
            }

            for (int d = 0; d < 4; ++d)
            {
                if (board_has_five_from(board, x, y, directions[d][0], directions[d][1], player))
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}

/**
 * @brief Test if playing at (x, y) makes the player complete five in a row.
 *
 * Evaluates both directions along each axis to count the number of connected
 * stones that would result from the move.
 *
 * @param board Current board state.
 * @param x Column of the hypothetical move.
 * @param y Row of the hypothetical move.
 * @param player Stone color being evaluated.
 * @return 1 if the move yields five in a row, 0 otherwise.
 */
static int move_completes_five(const board_t *board, int x, int y, int player)
{
    if (!board || !board->cells || player == CELL_EMPTY || !board_inside(board, x, y))
    {
        return 0;
    }

    const int directions[4][2] = {
        {1, 0},
        {0, 1},
        {1, 1},
        {1, -1},
    };

    for (int d = 0; d < 4; ++d)
    {
        int count = 1;
        int nx = x + directions[d][0];
        int ny = y + directions[d][1];

        while (board_get_cell(board, nx, ny) == player)
        {
            ++count;
            nx += directions[d][0];
            ny += directions[d][1];
        }

        nx = x - directions[d][0];
        ny = y - directions[d][1];

        while (board_get_cell(board, nx, ny) == player)
        {
            ++count;
            nx -= directions[d][0];
            ny -= directions[d][1];
        }

        if (count >= 5)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Assign a heuristic score to a contiguous stone sequence.
 *
 * @param length Number of consecutive stones for the same player.
 * @param open_ends Count of empty cells at the sequence's ends (0-2).
 * @return Scoring value favoring longer sequences and open ends.
 */
static int score_sequence(int length, int open_ends)
{
    if (length >= 5)
    {
        return WIN_SCORE;
    }

    if (length <= 0 || open_ends <= 0)
    {
        return 0;
    }

    switch (length)
    {
        case 4:
            return open_ends == 2 ? 100000 : 10000;
        case 3:
            return open_ends == 2 ? 10000 : 1000;
        case 2:
            return open_ends == 2 ? 1000 : 100;
        case 1:
            return 10;
        default:
            return 0;
    }
}

/**
 * @brief Evaluate the strength of a stone in a single direction.
 *
 * Extends from (x, y) along +/- (dx, dy), counting contiguous stones and open
 * ends to produce a heuristic score.
 *
 * @param board Board describing the current position.
 * @param x Origin column.
 * @param y Origin row.
 * @param dx X delta of the direction to inspect.
 * @param dy Y delta of the direction to inspect.
 * @param player Stone color being evaluated.
 * @return Score assigned to this directional sequence.
 */
static int evaluate_direction(const board_t *board, int x, int y, int dx, int dy, int player)
{
    int count = 1;
    int nx = x + dx;
    int ny = y + dy;

    while (board_get_cell(board, nx, ny) == player)
    {
        ++count;
        nx += dx;
        ny += dy;
    }

    const int forward_open = board_get_cell(board, nx, ny) == CELL_EMPTY;

    nx = x - dx;
    ny = y - dy;

    while (board_get_cell(board, nx, ny) == player)
    {
        ++count;
        nx -= dx;
        ny -= dy;
    }

    const int backward_open = board_get_cell(board, nx, ny) == CELL_EMPTY;
    const int open_ends = (forward_open ? 1 : 0) + (backward_open ? 1 : 0);

    return score_sequence(count, open_ends);
}

/**
 * @brief Score a potential move by summing directional analyses.
 *
 * Evaluates each of the four axes around (x, y) for @p player without
 * modifying the board and returns the combined heuristic score.
 *
 * @param board Board to evaluate.
 * @param x Candidate column.
 * @param y Candidate row.
 * @param player Stone color being evaluated.
 * @return Combined heuristic score for the move.
 */
static int evaluate_move_potential(const board_t *board, int x, int y, int player)
{
    if (!board || !board->cells || !board_inside(board, x, y))
    {
        return 0;
    }

    const int directions[4][2] = {
        {1, 0},
        {0, 1},
        {1, 1},
        {1, -1},
    };

    int score = 0;

    for (int d = 0; d < 4; ++d)
    {
        score += evaluate_direction(board, x, y, directions[d][0], directions[d][1], player);
    }

    return score;
}

/**
 * @brief Combine attack and defense scores for move ordering.
 *
 * Gives more weight to defensive sequences unless a winning move is available,
 * in which case the score emphasizes immediate completion.
 *
 * @param board Board to score on.
 * @param x Candidate column.
 * @param y Candidate row.
 * @return Relative score used to rank candidate moves.
 */
static int score_move(const board_t *board, int x, int y)
{
    const int attack = evaluate_move_potential(board, x, y, CELL_ME);
    const int defense = evaluate_move_potential(board, x, y, CELL_OPPONENT);

    if (attack >= WIN_SCORE || defense >= WIN_SCORE)
    {
        return WIN_SCORE * 2 + attack + defense;
    }

    return attack * 2 + defense * 3;
}

/**
 * @brief Insert a candidate move into the bounded list sorted by score.
 *
 * Keeps the @p moves array limited to @p max_moves elements, evicting the worst
 * entry when a higher-scoring move appears.
 *
 * @param moves Candidate move array.
 * @param count In/out count of valid moves stored.
 * @param max_moves Capacity of the array.
 * @param x Column of the candidate move.
 * @param y Row of the candidate move.
 * @param score Score associated with the move.
 */
static void insert_candidate(move_t *moves, int *count, int max_moves, int x, int y, int score)
{
    if (*count < max_moves)
    {
        moves[*count].x = x;
        moves[*count].y = y;
        moves[*count].score = score;
        ++(*count);
        return;
    }

    int worst = 0;

    for (int i = 1; i < max_moves; ++i)
    {
        if (moves[i].score < moves[worst].score)
        {
            worst = i;
        }
    }

    if (score > moves[worst].score)
    {
        moves[worst].x = x;
        moves[worst].y = y;
        moves[worst].score = score;
    }
}

/**
 * @brief Sort candidate moves in descending order using insertion sort.
 *
 * Ensures that higher-scoring moves are tried earlier by the search.
 *
 * @param moves Candidate move array.
 * @param count Number of elements stored in the array.
 */
static void sort_moves(move_t *moves, int count)
{
    for (int i = 1; i < count; ++i)
    {
        move_t key = moves[i];
        int j = i - 1;

        while (j >= 0 && moves[j].score < key.score)
        {
            moves[j + 1] = moves[j];
            --j;
        }

        moves[j + 1] = key;
    }
}

/**
 * @brief Detect whether playing at (x, y) is tactically forced.
 *
 * A move is considered critical when it either results in an immediate win for
 * us or blocks the opponent from doing so on the next turn. Critical moves are
 * never removed during redundancy filtering.
 *
 * @param board Current board state.
 * @param x Column index of the candidate move.
 * @param y Row index of the candidate move.
 * @return 1 when the move is critical, 0 otherwise.
 */
static int is_critical_move(const board_t *board, int x, int y)
{
    if (!board)
    {
        return 0;
    }

    if (move_completes_five(board, x, y, CELL_ME))
    {
        return 1;
    }

    if (move_completes_five(board, x, y, CELL_OPPONENT))
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Encode the eight neighboring cells around (x, y).
 *
 * Each neighbor contributes two bits (empty, our stone, opponent stone, border)
 * so the final key fits in 16 bits. These keys allow locally identical moves to
 * be detected and treated as redundant.
 *
 * @param board Board used for the lookup.
 * @param x Column of the center cell.
 * @param y Row of the center cell.
 * @return Compact key describing the neighborhood around the move.
 */
static unsigned int encode_local_pattern(const board_t *board, int x, int y)
{
    static const int offsets[8][2] = {
        {-1, -1},
        {0, -1},
        {1, -1},
        {-1, 0},
        {1, 0},
        {-1, 1},
        {0, 1},
        {1, 1},
    };

    unsigned int key = 0;

    for (int i = 0; i < 8; ++i)
    {
        const int nx = x + offsets[i][0];
        const int ny = y + offsets[i][1];
        const int value = board_get_cell(board, nx, ny);

        unsigned int encoded = 0;

        switch (value)
        {
            case CELL_ME:
                encoded = 1;
                break;
            case CELL_OPPONENT:
                encoded = 2;
                break;
            case CELL_SPECIAL:
                encoded = 3;
                break;
            case CELL_EMPTY:
            default:
                encoded = 0;
                break;
        }

        key = (key << 2) | encoded;
    }

    return key;
}

/**
 * @brief Remove redundant moves that share identical local patterns.
 *
 * Preserves the relative order (already sorted by score) and keeps up to
 * MAX_MOVES_PER_PATTERN non-critical moves per pattern while leaving all
 * critical moves untouched.
 *
 * @param board Current board state.
 * @param moves Candidate move array.
 * @param count Number of entries stored in @p moves.
 * @return Updated number of moves after filtering.
 */
static int weed_redundant_moves(const board_t *board, move_t *moves, int count)
{
    if (!board || !moves || count <= 1)
    {
        return count;
    }

    unsigned char pattern_counts[PATTERN_KEY_COUNT] = {0};
    int write_index = 0;

    for (int i = 0; i < count; ++i)
    {
        const unsigned int pattern = encode_local_pattern(board, moves[i].x, moves[i].y);
        const int critical = is_critical_move(board, moves[i].x, moves[i].y);

        if (!critical)
        {
            if (pattern < PATTERN_KEY_COUNT && pattern_counts[pattern] >= MAX_MOVES_PER_PATTERN)
            {
                continue;
            }

            if (pattern < PATTERN_KEY_COUNT)
            {
                ++pattern_counts[pattern];
            }
        }

        moves[write_index++] = moves[i];
    }

    return write_index;
}

/**
 * @brief Compute a heuristic evaluation of the current board.
 *
 * Rewards sequences for CELL_ME, penalizes those for CELL_OPPONENT, and detects
 * immediate wins or losses.
 *
 * @param board Board to evaluate.
 * @return Positive score for favorable positions, negative for unfavorable.
 */
static int evaluate_board(const board_t *board)
{
    if (!board || !board->cells)
    {
        return 0;
    }

    if (board_has_five(board, CELL_ME))
    {
        return WIN_SCORE;
    }

    if (board_has_five(board, CELL_OPPONENT))
    {
        return -WIN_SCORE;
    }

    int score = 0;
    const int directions[4][2] = {
        {1, 0},
        {0, 1},
        {1, 1},
        {1, -1},
    };

    for (int y = 0; y < board->size; ++y)
    {
        for (int x = 0; x < board->size; ++x)
        {
            const int value = board_get_cell(board, x, y);

            if (value != CELL_ME && value != CELL_OPPONENT)
            {
                continue;
            }

            for (int d = 0; d < 4; ++d)
            {
                const int dx = directions[d][0];
                const int dy = directions[d][1];

                const int prev_x = x - dx;
                const int prev_y = y - dy;

                if (board_get_cell(board, prev_x, prev_y) == value)
                {
                    continue;
                }

                int length = 0;
                int cx = x;
                int cy = y;

                while (board_get_cell(board, cx, cy) == value)
                {
                    ++length;
                    cx += dx;
                    cy += dy;
                }

                int open_ends = 0;

                if (board_get_cell(board, prev_x, prev_y) == CELL_EMPTY)
                {
                    ++open_ends;
                }

                if (board_get_cell(board, cx, cy) == CELL_EMPTY)
                {
                    ++open_ends;
                }

                const int seq_score = score_sequence(length, open_ends);

                if (value == CELL_ME)
                {
                    score += seq_score;
                }
                else
                {
                    score -= seq_score;
                }
            }
        }
    }

    return score;
}

/**
 * @brief Determine if an empty cell is near any placed stone.
 *
 * Searches within a Manhattan square of the given @p distance to focus move
 * generation on relevant regions.
 *
 * @param board Board to inspect.
 * @param x Column of the candidate cell.
 * @param y Row of the candidate cell.
 * @param distance Radius, in cells, to examine around the target.
 * @return 1 if a neighbor exists, 0 otherwise.
 */
static int has_neighbor(const board_t *board, int x, int y, int distance)
{
    for (int dy = -distance; dy <= distance; ++dy)
    {
        for (int dx = -distance; dx <= distance; ++dx)
        {
            if (dx == 0 && dy == 0)
            {
                continue;
            }

            const int nx = x + dx;
            const int ny = y + dy;

            if (!board_inside(board, nx, ny))
            {
                continue;
            }

            const int index = board_cell_index(board, nx, ny);

            if (index >= 0 && board->cells[index] != CELL_EMPTY)
            {
                return 1;
            }
        }
    }

    return 0;
}

/**
 * @brief Build a prioritized list of promising moves.
 *
 * Limits the number of returned moves to @p max_moves and favors cells near
 * existing stones as determined by the scoring heuristics. After scoring,
 * redundant moves that share the same local pattern are culled so the search
 * explores only the most representative options.
 *
 * @param board Board whose moves will be generated.
 * @param moves Output array for move_t structures.
 * @param max_moves Capacity of the @p moves array.
 * @return Number of candidate moves written.
 */
static int collect_candidate_moves(const board_t *board, move_t *moves, int max_moves)
{
    if (!board || !board->cells || !moves || max_moves <= 0)
    {
        return 0;
    }

    int has_stone = 0;

    for (int i = 0; i < board->capacity; ++i)
    {
        if (board->cells[i] != CELL_EMPTY)
        {
            has_stone = 1;
            break;
        }
    }

    if (!has_stone)
    {
        const int center = board->size / 2;
        moves[0].x = center;
        moves[0].y = center;
        moves[0].score = 0;
        return 1;
    }

    int count = 0;

    for (int y = 0; y < board->size; ++y)
    {
        for (int x = 0; x < board->size; ++x)
        {
            const int index = board_cell_index(board, x, y);

            if (index < 0 || board->cells[index] != CELL_EMPTY)
            {
                continue;
            }

            if (!has_neighbor(board, x, y, NEIGHBOR_RADIUS))
            {
                continue;
            }

            const int score = score_move(board, x, y);
            insert_candidate(moves, &count, max_moves, x, y, score);
        }
    }

    if (count == 0)
    {
        for (int y = 0; y < board->size && count < max_moves; ++y)
        {
            for (int x = 0; x < board->size && count < max_moves; ++x)
            {
                const int index = board_cell_index(board, x, y);

                if (index >= 0 && board->cells[index] == CELL_EMPTY)
                {
                    moves[count].x = x;
                    moves[count].y = y;
                    moves[count].score = 0;
                    ++count;
                }
            }
        }
    }

    if (count > 1)
    {
        sort_moves(moves, count);
        count = weed_redundant_moves(board, moves, count);
    }

    return count;
}

/**
 * @brief Recursive alpha-beta minimax search for the best move.
 *
 * Alternates between maximizing and minimizing layers, pruning the search tree
 * using alpha/beta bounds and stopping when depth reaches zero or the board is
 * full.
 *
 * @param board Mutable board state.
 * @param depth Remaining search ply.
 * @param max_depth Initial maximum depth (used for distance-from-win bonuses).
 * @param maximizing Non-zero when it is our turn to play.
 * @param alpha Alpha bound for pruning.
 * @param beta Beta bound for pruning.
 * @param last_x Column of the last move played.
 * @param last_y Row of the last move played.
 * @param last_player Stone color of the last move.
 * @return Heuristic evaluation propagated up the tree.
 */
static int minimax(board_t *board, int depth, int max_depth, int maximizing, int alpha, int beta, int last_x, int last_y, int last_player)
{
    const int original_alpha = alpha;
    const int original_beta = beta;
    int cached_value = 0;

    if (transposition_lookup(board->zobrist_hash, depth, alpha, beta, &cached_value))
    {
        return cached_value;
    }

    if (last_player == CELL_ME && move_completes_five(board, last_x, last_y, CELL_ME))
    {
        const int win_value = WIN_SCORE - (max_depth - depth);
        transposition_store(board->zobrist_hash, depth, win_value, TT_FLAG_EXACT);
        return win_value;
    }

    if (last_player == CELL_OPPONENT && move_completes_five(board, last_x, last_y, CELL_OPPONENT))
    {
        const int loss_value = -WIN_SCORE + (max_depth - depth);
        transposition_store(board->zobrist_hash, depth, loss_value, TT_FLAG_EXACT);
        return loss_value;
    }

    if (depth == 0 || board_is_full(board))
    {
        const int eval = evaluate_board(board);
        transposition_store(board->zobrist_hash, depth, eval, TT_FLAG_EXACT);
        return eval;
    }

    move_t moves[MAX_CANDIDATE_MOVES];
    const int move_count = collect_candidate_moves(board, moves, MAX_CANDIDATE_MOVES);

    if (move_count <= 0)
    {
        const int eval = evaluate_board(board);
        transposition_store(board->zobrist_hash, depth, eval, TT_FLAG_EXACT);
        return eval;
    }

    if (maximizing)
    {
        int best = INT_MIN;

        for (int i = 0; i < move_count; ++i)
        {
            const int index = board_cell_index(board, moves[i].x, moves[i].y);

            if (index < 0 || board->cells[index] != CELL_EMPTY)
            {
                continue;
            }

            board_apply_move_internal(board, index, CELL_ME);
            const int value = minimax(board, depth - 1, max_depth, 0, alpha, beta, moves[i].x, moves[i].y, CELL_ME);
            board_remove_move_internal(board, index, CELL_ME);

            if (value > best)
            {
                best = value;
            }

            if (value > alpha)
            {
                alpha = value;
            }

            if (beta <= alpha)
            {
                break;
            }
        }

        transposition_flag_t flag = TT_FLAG_EXACT;

        if (best <= original_alpha)
        {
            flag = TT_FLAG_UPPERBOUND;
        }
        else if (best >= original_beta)
        {
            flag = TT_FLAG_LOWERBOUND;
        }

        transposition_store(board->zobrist_hash, depth, best, flag);
        return best;
    }

    int best = INT_MAX;

    for (int i = 0; i < move_count; ++i)
    {
        const int index = board_cell_index(board, moves[i].x, moves[i].y);

        if (index < 0 || board->cells[index] != CELL_EMPTY)
        {
            continue;
        }

        board_apply_move_internal(board, index, CELL_OPPONENT);
        const int value = minimax(board, depth - 1, max_depth, 1, alpha, beta, moves[i].x, moves[i].y, CELL_OPPONENT);
        board_remove_move_internal(board, index, CELL_OPPONENT);

        if (value < best)
        {
            best = value;
        }

        if (value < beta)
        {
            beta = value;
        }

        if (beta <= alpha)
        {
            break;
        }
    }

    transposition_flag_t flag = TT_FLAG_EXACT;

    if (best <= original_alpha)
    {
        flag = TT_FLAG_UPPERBOUND;
    }
    else if (best >= original_beta)
    {
        flag = TT_FLAG_LOWERBOUND;
    }

    transposition_store(board->zobrist_hash, depth, best, flag);

    return best;
}

/**
 * @brief Evaluate the score of a move at the root of the minimax tree.
 *
 * Applies the candidate move to the provided board, optionally recursing into
 * the rest of the minimax search, and restores the board before returning.
 *
 * @param board Board used for the simulation (modified and restored in place).
 * @param move Move being evaluated.
 * @param depth Remaining search depth.
 * @param alpha Current alpha bound for pruning.
 * @param beta Current beta bound for pruning.
 * @return Calculated score, or INT_MIN when the move cannot be applied.
 */
static int evaluate_root_move(board_t *board, const move_t *move, int depth, int alpha, int beta)
{
    if (!board || !move || !board->cells)
    {
        return INT_MIN;
    }

    const int index = board_cell_index(board, move->x, move->y);

    if (index < 0 || board->cells[index] != CELL_EMPTY)
    {
        return INT_MIN;
    }

    board_apply_move_internal(board, index, CELL_ME);
    int score = 0;

    if (move_completes_five(board, move->x, move->y, CELL_ME))
    {
        score = WIN_SCORE;
    }
    else if (depth > 1)
    {
        score = minimax(board, depth - 1, depth, 0, alpha, beta, move->x, move->y, CELL_ME);
    }
    else
    {
        score = evaluate_board(board);
    }

    board_remove_move_internal(board, index, CELL_ME);

    return score;
}

/**
 * @brief Evaluate a subset of root moves in a worker thread.
 *
 * Each worker clones the board state, evaluates every move assigned to it, and
 * updates the shared best score and alpha bound while keeping the priority of
 * earlier moves when scores tie.
 *
 * @param arg Pointer to a minimax_thread_data_t describing the work chunk.
 * @return Always NULL to satisfy the pthread signature.
 */
static void *minimax_thread_worker(void *arg)
{
    minimax_thread_data_t *data = (minimax_thread_data_t *)arg;

    if (!data || !data->board || !data->board->cells || !data->moves || !data->buffer || !data->shared_mutex || !data->shared_alpha || !data->shared_best_score || !data->shared_best_move || !data->shared_best_index)
    {
        return NULL;
    }

    board_t local_board = *data->board;
    memcpy(data->buffer, data->board->cells, data->copy_bytes);
    local_board.cells = data->buffer;

    for (int i = data->thread_index; i < data->move_count; i += data->thread_count)
    {
        pthread_mutex_lock(data->shared_mutex);
        const int alpha_snapshot = *data->shared_alpha;
        pthread_mutex_unlock(data->shared_mutex);

        const int score = evaluate_root_move(&local_board, &data->moves[i], data->depth, alpha_snapshot, data->beta);

        if (score == INT_MIN)
        {
            continue;
        }

        pthread_mutex_lock(data->shared_mutex);

        if (*data->shared_best_index < 0 || score > *data->shared_best_score || (score == *data->shared_best_score && i < *data->shared_best_index))
        {
            *data->shared_best_score = score;
            *data->shared_best_move = data->moves[i];
            *data->shared_best_index = i;
        }

        if (score > *data->shared_alpha)
        {
            *data->shared_alpha = score;
        }

        pthread_mutex_unlock(data->shared_mutex);
    }

    return NULL;
}

/**
 * @brief Run the minimax root evaluations sequentially.
 *
 * Serves as both the baseline implementation and a fallback path whenever the
 * parallel machinery cannot be used (e.g., due to allocation failures).
 *
 * @param board Board describing the current state (modified and restored).
 * @param moves Candidate move array.
 * @param move_count Number of moves stored in @p moves.
 * @param depth Search depth.
 * @param out_x Output pointer receiving the chosen column.
 * @param out_y Output pointer receiving the chosen row.
 * @return 1 on success, 0 when no legal move could be evaluated.
 */
static int find_best_move_single_thread(board_t *board, const move_t *moves, int move_count, int depth, int *out_x, int *out_y)
{
    if (!board || !moves || move_count <= 0 || !out_x || !out_y)
    {
        return 0;
    }

    int best_score = INT_MIN;
    move_t best_move = moves[0];
    int found_valid = 0;
    int alpha = -WIN_SCORE * 2;
    const int beta = WIN_SCORE * 2;

    for (int i = 0; i < move_count; ++i)
    {
        const int score = evaluate_root_move(board, &moves[i], depth, alpha, beta);

        if (score == INT_MIN)
        {
            continue;
        }

        found_valid = 1;

        if (score > best_score)
        {
            best_score = score;
            best_move = moves[i];
        }

        if (score > alpha)
        {
            alpha = score;
        }
    }

    if (!found_valid)
    {
        return 0;
    }

    *out_x = best_move.x;
    *out_y = best_move.y;

    return 1;
}

/**
 * @brief Dispatch root move evaluations across multiple worker threads.
 *
 * Clones the board state for each worker so the minimax recursion can mutate it
 * privately while all threads coordinate via a shared alpha value and best move
 * record. Falls back to the caller when resources cannot be acquired.
 *
 * @param board Board describing the current position (read-only to the workers).
 * @param moves Candidate move array.
 * @param move_count Number of moves stored in @p moves.
 * @param depth Search depth.
 * @param thread_count Number of worker threads to launch.
 * @param out_x Output pointer receiving the chosen column.
 * @param out_y Output pointer receiving the chosen row.
 * @return 1 when a move was successfully determined, 0 otherwise.
 */
static int run_parallel_root_search(const board_t *board, const move_t *moves, int move_count, int depth, int thread_count, int *out_x, int *out_y)
{
    if (!board || !board->cells || !moves || move_count <= 0 || !out_x || !out_y || thread_count <= 1 || board->capacity <= 0)
    {
        return 0;
    }

    pthread_t *threads = calloc((size_t)thread_count, sizeof(pthread_t));
    minimax_thread_data_t *thread_data = calloc((size_t)thread_count, sizeof(*thread_data));

    if (!threads || !thread_data)
    {
        free(threads);
        free(thread_data);
        return 0;
    }

    pthread_mutex_t shared_mutex;

    if (pthread_mutex_init(&shared_mutex, NULL) != 0)
    {
        free(thread_data);
        free(threads);
        return 0;
    }

    int shared_best_score = INT_MIN;
    int shared_best_index = -1;
    move_t shared_best_move = moves[0];
    int shared_alpha = -WIN_SCORE * 2;
    const int beta = WIN_SCORE * 2;
    const size_t copy_bytes = (size_t)board->capacity * sizeof(int);

    for (int i = 0; i < thread_count; ++i)
    {
        thread_data[i].buffer = malloc(copy_bytes);

        if (!thread_data[i].buffer)
        {
            for (int j = 0; j <= i; ++j)
            {
                free(thread_data[j].buffer);
            }

            pthread_mutex_destroy(&shared_mutex);
            free(thread_data);
            free(threads);
            return 0;
        }
    }

    for (int i = 0; i < thread_count; ++i)
    {
        thread_data[i].board = board;
        thread_data[i].moves = moves;
        thread_data[i].move_count = move_count;
        thread_data[i].depth = depth;
        thread_data[i].thread_index = i;
        thread_data[i].thread_count = thread_count;
        thread_data[i].beta = beta;
        thread_data[i].shared_alpha = &shared_alpha;
        thread_data[i].shared_best_score = &shared_best_score;
        thread_data[i].shared_best_index = &shared_best_index;
        thread_data[i].shared_best_move = &shared_best_move;
        thread_data[i].shared_mutex = &shared_mutex;
        thread_data[i].copy_bytes = copy_bytes;
    }

    int created_threads = 0;
    int success = 1;

    for (int i = 0; i < thread_count; ++i)
    {
        if (pthread_create(&threads[i], NULL, minimax_thread_worker, &thread_data[i]) != 0)
        {
            success = 0;
            break;
        }

        ++created_threads;
    }

    for (int i = 0; i < created_threads; ++i)
    {
        pthread_join(threads[i], NULL);
    }

    int result_ready = 0;

    if (success && shared_best_index >= 0)
    {
        *out_x = shared_best_move.x;
        *out_y = shared_best_move.y;
        result_ready = 1;
    }

    for (int i = 0; i < thread_count; ++i)
    {
        free(thread_data[i].buffer);
    }

    pthread_mutex_destroy(&shared_mutex);
    free(thread_data);
    free(threads);

    return result_ready;
}

/**
 * @brief Pick the best move using the minimax search with heuristics.
 *
 * Generates a list of candidate moves, runs the minimax search on each, and
 * returns the coordinates that yield the highest score. When more than one
 * worker thread is configured the root move evaluations are processed in
 * parallel to improve responsiveness.
 *
 * @param board Board with the current position.
 * @param depth Search depth limit.
 * @param out_x Output pointer receiving the chosen column.
 * @param out_y Output pointer receiving the chosen row.
 * @return 1 if a move is found, 0 otherwise.
 */
int board_select_minimax_move(board_t *board, int depth, int *out_x, int *out_y)
{
    if (!board || !board->cells || !out_x || !out_y || board->size <= 0)
    {
        return 0;
    }

    move_t moves[MAX_CANDIDATE_MOVES];
    const int move_count = collect_candidate_moves(board, moves, MAX_CANDIDATE_MOVES);

    if (move_count <= 0)
    {
        return 0;
    }

    int configured_threads = MINIMAX_THREAD_COUNT;

    if (configured_threads < 1)
    {
        configured_threads = 1;
    }

    if (configured_threads > move_count)
    {
        configured_threads = move_count;
    }

    if (configured_threads >= 2 && run_parallel_root_search(board, moves, move_count, depth, configured_threads, out_x, out_y))
    {
        return 1;
    }

    return find_best_move_single_thread(board, moves, move_count, depth, out_x, out_y);
}
