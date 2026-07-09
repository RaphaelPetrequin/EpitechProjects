##
## EPITECH PROJECT, 2024
## B-CPE-200-STG-2-1-robotfactory-leo.quinzler
## File description:
## Makefile
##

CC = gcc

CFLAGS = -I./include -pedantic -Wall -Wextra -Werror -g3

SRC_DIR = src

OBJ_DIR = object

MAIN =	$(SRC_DIR)/main.c

STDIO =	\
	$(SRC_DIR)/stdio/my_print_my.c \
	$(SRC_DIR)/stdio/my_printf.c \
	$(SRC_DIR)/stdio/print_my.c

STDLIB = \
	$(SRC_DIR)/stdlib/my_atoi.c \
	$(SRC_DIR)/stdlib/my_calloc.c \
	$(SRC_DIR)/stdlib/my_memcpy.c \
	$(SRC_DIR)/stdlib/my_realloc.c

STRING = \
	$(SRC_DIR)/string/my_memset.c \
	$(SRC_DIR)/string/my_str_to_word_array.c \
	$(SRC_DIR)/string/my_str_to_word_array_spaces.c \
	$(SRC_DIR)/string/my_str.c \
	$(SRC_DIR)/string/my_strchr.c \
	$(SRC_DIR)/string/my_strncpy.c \
	$(SRC_DIR)/string/my_strndup.c \
	$(SRC_DIR)/string/my_strstr.c \
	$(SRC_DIR)/string/my_strtok.c \
	$(SRC_DIR)/string/my_trim.c \

PARSE = \
	$(SRC_DIR)/parse/read_file.c \
	$(SRC_DIR)/parse/format_file.c \
	$(SRC_DIR)/parse/wrong_arg.c \
	$(SRC_DIR)/parse/parse_arguments.c \
	$(SRC_DIR)/parse/parse_instructions.c

ALGO = \
	$(SRC_DIR)/algo/create_cor.c \
	$(SRC_DIR)/algo/my_htonl.c \
	$(SRC_DIR)/algo/instructions.c \
	$(SRC_DIR)/algo/write_instructions.c

SRC = $(MAIN) $(PARSE) $(STDIO) $(STDLIB) $(STRING) op/op.c $(ALGO)

OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))

NAME = asm

all: $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -o $@ -c $<

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) -o $(NAME) $^
	@printf "[\033[1;32mSUCCESS\033[0m] Compiled %s\n" $(NAME)

clean:
	@rm -rf $(OBJ_DIR)
	@printf "[\033[1;32mCLEAN\033[0m] Removed object directory\n"

fclean: clean
	@rm -f $(NAME)
	@rm -f coding-style-reports.log
	@printf "[\033[1;32mFCLEAN\033[0m] Removed %s\n" $(NAME)

re: fclean all

.SILENT:
.PHONY: all clean fclean re
