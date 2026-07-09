##
## EPITECH PROJECT, 2023
## Makefile
## File description:
## make files
##

SRC =	main.c

TEST =	tests/test.c

OBJ	=	$(SRC:.c=.o)

NAME	=	a.out

FLAGTEST	=	--coverage -lcriterion

all:	$(NAME)

$(NAME):	$(OBJ)
	@gcc -o $(NAME) $(OBJ)

clean:
	@rm -f $(OBJ)

fclean: clean
	@rm -f $(NAME)

re: fclean all

tests_run:
	@gcc -o $(NAME) $(TEST) $(FLAGTEST)

tclean:
	@rm a-test*
