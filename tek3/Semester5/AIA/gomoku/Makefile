.SILENT:

NAME	=	pbrain-gomoku-ai

CC		=	gcc
CFLAGS	=	-Wall -Wextra -Werror -Iincludes -pthread

SRC		=	$(wildcard src/*.c)
OBJ		=	$(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
