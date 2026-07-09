##
## EPITECH PROJECT, 2023
## Makefile
## File description:
## make files
##

SRC	=	my_putstr.c	\
		my_strlen.c	\
		my_getnbr.c	\
		my_strdup.c	\
		my_strcmp.c	\
		my_strcat.c	\
		my_revstr.c	\
		my_strncmp.c	\
		my_putchar.c	\
		my_put_nbr.c	\
		my_str_to_array.c	\
		my_strcapitalize.c	\
		my_str_to_word_array_condition.c

OBJ	=	$(SRC:.c=.o)

NAME	=	libmy.a

libmy.a:	$(OBJ)
		@ar rc $(NAME) $(OBJ)

all:	libmy.a

clean:
	@rm -f $(OBJ)
	@rm -f *~
	@rm -f '#*#'
	@rm -f vgcore.*
	@rm -f coding-style-reports.log

fclean: clean
	@rm -f $(NAME)

re: fclean all
