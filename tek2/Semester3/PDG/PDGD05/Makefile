##
## EPITECH PROJECT, 2025
## MAKEFILE
## File description:
## Makefile
##

.SILENT:

.PHONY: all clean fclean re

SRC	=	string_init.c		\
		string_destroy.c	\
		assign_s.c			\
		assign_c.c			\
		append_s.c			\
		append_c.c			\
		at.c				\
		clear.c				\
		length.c			\
		compare_s.c			\
		compare_c.c			\
		copy.c				\
		c_str.c				\
		empty.c				\
		find_s.c			\
		find_c.c			\
		insert_s.c			\
		insert_c.c			\
		to_int.c			\
		split_s.c			\
		split_c.c			\
		print.c				\
		join_c.c			\
		join_s.c			\
		substr.c

OBJ	=	$(SRC:.c=.o)

NAME	=	 libstring.a

all:	$(NAME)

$(NAME):	$(OBJ)
	ar rc $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all
