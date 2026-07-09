##
## EPITECH PROJECT, 2025
## B-PDG-300-STG-3-1-PDGD04am-raphael.petrequin
## File description:
## Makefile
##

SRC	=	z.c

CFLAGS = -std=gnu17 -Wall -Wextra

OBJ	=	$(SRC:.c=.o)

NAME	=	z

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

.PHONY: all clean fclean re

.SILENT: all clean fclean re
