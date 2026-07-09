##
## EPITECH PROJECT, 2024
## Rush03
## File description:
## Makefile
##

.SILENT:

SRC = $(wildcard src/*.cpp)\
	  $(wildcard src/modules/*.cpp)\
	  $(wildcard src/display/*.cpp)\
	  $(wildcard src/display/helper/*.cpp)\
	  $(wildcard src/modules/helper/*.cpp)

OBJ = $(SRC:.cpp=.o)

CPPFLAGS += -Wall -Wextra -Werror -I ./include/
LDFLAGS = -lncurses -lsfml-graphics -lsfml-window -lsfml-system

NAME = MyGKrellm

all: $(NAME)

$(NAME): $(OBJ)
	g++ $(CPPFLAGS) -o $(NAME) $(OBJ) $(LDFLAGS)
	printf "[%s] - Successfully compiled\n" $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

debug: CPPFLAGS += -g

debug: re
	printf "[%s] - Debug mode enabled\n" $(NAME)

.PHONY: all clean fclean debug re
