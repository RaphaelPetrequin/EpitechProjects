##
## EPITECH PROJECT, 2025
## panoramix
## File description:
## Makefile
##

.SILENT:

CFLAGS += -Wall -Wextra -Werror

SRC = $(wildcard src/*.c) $(wildcard src/**/*.c)
BUILD = build
OBJ = $(patsubst src/%.c, $(BUILD)/%.o, $(SRC))
NAME = panoramix

all: $(NAME)

$(NAME): $(OBJ)
	gcc $(CFLAGS) -o $(NAME) $(OBJ)
	printf "[%s] - Successfully compiled\n" $(NAME)

$(BUILD)/%.o: src/%.c
	mkdir -p $(dir $@)
	gcc $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

debug: CFLAGS += -g
debug: re
	printf "[%s] - Debug mode enabled\n" $(NAME)

.PHONY: all clean fclean re debug
