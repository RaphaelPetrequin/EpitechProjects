##
## EPITECH PROJECT, 2023
## MAKEFILE
## File description:
## Makefile
##

SRC	=	includes/openfile.c						\
		includes/is_valid_char.c				\
		includes/my_str_to_word_array_for_bsq.c	\
		get_number_from_first_line.c			\
		load_file_in_mem.c						\
		load_2d_arr_from_file.c					\
		make_int_array.c						\
		find_biggest_square.c					\
		my_getnbr.c								\
		my_strlen.c								\
		setting_up.c

OBJ	=	$(SRC:.c=.o)

NAME	=	setting_up

CFLAGS	=	-g

all:	$(NAME)

$(NAME):	$(OBJ)
		gcc -o $(NAME) $(OBJ)

clean:
		rm -f $(OBJ)

fclean:	clean
		rm -f $(NAME)

re:		fclean all
