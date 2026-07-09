##
## EPITECH PROJECT, 2024
## B-CPE-200-STG-2-1-robotfactory-leo.quinzler
## File description:
## Makefile
##

SRC	=	src/start.c \
		src/stop.c \
		src/main.c \
		src/manage_speed.c \
		src/manage_dir.c \
		src/parse_lidar.c \
		src/print_and_read.c \

CFLAGS = -g -pedantic -I./include -Wall -Werror -lm

OBJ	=	$(SRC:.c=.o)

NAME	=	ai

all:	$(NAME) clean

%.o:	%.c
	@$(CC) $(CFLAGS) -o $@ -c $<

$(NAME):	$(OBJ)
	@gcc -o $(NAME) $(OBJ)
	@printf "[\033[1;32mSUCCESS\033[0m] Compiled %s\n" $(NAME)

clean:
	@rm -f $(OBJ)
	@printf "[\033[1;32mCLEAN\033[0m] Removed object directory\n"

fclean:	clean
	@rm -f $(NAME)
	@printf "[\033[1;32mFCLEAN\033[0m] Removed %s\n" $(NAME)

re:	fclean all

sim: re
	@printf "[\033[1;33mSTARTING SIM\033[0m]\n"
	bash -c "./pipes.sh"

.PHONY: all clean fclean re sim
