##
## EPITECH PROJECT, 2025
## zappy_server
## File description:
## Makefile
##

.SILENT:

NAME	=   zappy_server
LIB	 =   lib/libmy.a

SRC   	=   $(wildcard src/*.c src/*/*.c src/*/*/*.c src/*/*/*/*.c \
		src/*/*/*/*/*.c src/*/*/*/*/*/*.c src/*/*/*/*/*/*/*.c)
CLIB	=   $(wildcard lib/my/*.c lib/my/*/*.c)

OBJ		=	$(SRC:.c=.o)
OLIB	=	$(CLIB:.c=.o)

IFLAGS	=	-I./include -I./lib/include -I./include/enum \
	-I./include/command

LFLAGS	=	-L./lib -lmy

WFLAGS	=	-Wall -Wconversion -Wpedantic\
	-Wsign-compare -Wtype-limits -Walloca \
	-Wmissing-field-initializers -Wunused-variable \
	-Wcast-qual -Wduplicated-branches \
	-Winit-self -Wuninitialized

CFLAGS  =   $(IFLAGS) $(WFLAGS) $(LFLAGS)

%.o: %.c
	gcc -c $(CFLAGS) $< -o $@

$(LIB): $(OLIB)
	ar rc $(LIB) $(OLIB)
	echo "[✔] - Library created: $(LIB)"

$(NAME): $(OBJ) $(LIB)
	gcc -o $(NAME) $(OBJ) $(CFLAGS) -g
	echo "[✔] - Build complete: $(NAME)"

all: $(NAME)

clean:
	rm -f $(OBJ)
	rm -f vgcore.*
	rm -f $(OLIB)
	rm -f $(LIB)
	echo "[✔] - Clean complete"

fclean: clean
	rm -f $(NAME)
	echo "[✔] - Full clean complete"

re: fclean all

debug: CFLAGS += -g
debug: re
	printf "[%s] — Debug mode enabled\n" $(NAME)

.PHONY: all clean fclean re debug
