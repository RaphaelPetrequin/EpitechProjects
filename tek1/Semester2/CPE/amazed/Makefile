##
## EPITECH PROJECT, 2023
## Makefile
## File description:
## make files
##

SRC =	src/algo.c	\
		src/amazed.c	\
		src/parser.c	\
		src/parser_usefull_function.c	\
		linked_list/my_add.c	\
		linked_list/my_del.c	\
		linked_list/my_disp.c	\
		src/handle_errors.c	\
		src/handle_tunnels.c \
		src/error_handling.c	\
		src/handling_parsing.c	\
		src/handle_moves.c	\
		src/error_handling_two.c

OBJ	=	$(SRC:.c=.o)

NAME	=	amazed

CFLAGS	=	-g -I./include

PRINTF	=	-L./lib/ -lmy

all:	$(NAME)

$(NAME):	$(OBJ)
	@make -C lib
	@gcc -o $(NAME) $(OBJ) $(CFLAGS) $(PRINTF)

clean:
	@rm -f $(OBJ)
	@rm -f *~
	@rm -f '#*#'
	@rm -f vgcore.*
	@rm -f coding-style-reports.log
	@bash -c "cd lib && make clean && cd .."

fclean: clean
	@rm -f $(NAME)
	@bash -c "cd lib && make fclean && cd .."

re: fclean all
