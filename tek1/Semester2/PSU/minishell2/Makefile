##
## EPITECH PROJECT, 2024
## B-CPE-110-STG-1-1-secured-raphael.petrequin
## File description:
## Makefile
##

SRC	=	src/printf/mini_printf.c			\
		src/printf/my_putchar.c				\
		src/printf/my_put_nbr.c				\
		src/printf/my_putstr.c				\
		src/printf/my_strlen.c				\
		src/str_fct/my_strcpy.c				\
		src/str_fct/my_strdup.c				\
		src/str_fct/my_strcmp.c				\
		src/str_fct/my_strcat.c				\
		src/str_fct/my_str2len.c			\
		src/str_fct/my_isalpha.c			\
		src/str_fct/my_strncmp.c			\
		src/str_fct/my_cleanstr.c			\
		src/str_fct/my_isalphanum.c			\
		src/minishell/execute_bin.c			\
		src/minishell/execute_command.c		\
		src/minishell/minishell2.c			\
		src/minishell/my_paths.c			\
		src/minishell/parsing.c				\
		src/minishell/pipe.c				\
		src/minishell/my_cd.c				\
		src/minishell/my_env.c				\
		src/minishell/my_setenv.c			\
		src/minishell/my_unsetenv.c			\
		src/minishell/redirections.c		\
		src/minishell/handle_ambiguous.c	\
		src/minishell/main.c

CFLAGS = -g -pedantic -I./include

OBJ	=	$(SRC:.c=.o)

NAME	= mysh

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

re:		all clean
