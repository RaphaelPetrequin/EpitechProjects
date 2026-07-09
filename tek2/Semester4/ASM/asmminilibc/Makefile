##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile
##

.SILENT:

SRC			=	src/strlen.asm		\
				src/strchr.asm		\
				src/strrchr.asm		\
				src/memset.asm		\
				src/memcpy.asm		\
				src/strcmp.asm		\
				src/memmove.asm		\
				src/strncmp.asm		\
				src/strcasecmp.asm	\
				src/strstr.asm		\
				src/strpbrk.asm		\
				src/strcspn.asm		\

OBJ			= 	$(SRC:.asm=.o)

LFLAGS		=	-w -L./ -lasm

NAME		=	libasm.so

TESTSRC		=	tests/test.c

NAMETEST	=	test

%.o: %.asm
	nasm -f elf64 $<

all: $(OBJ)
	ld -fPIC -shared $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re: fclean all

test: $(NAME)
	gcc -o $(NAMETEST) $(TESTSRC) $(LFLAGS)

tclean: fclean
	rm -f $(NAMETEST)

run: re test
	LD_LIBRARY_PATH=. ./$(NAMETEST)

.PHONY: all clean fclean re test tclean run