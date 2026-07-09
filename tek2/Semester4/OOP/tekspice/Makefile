##
## EPITECH PROJECT, 2025
## tekspice
## File description:
## Makefile
##

.SILENT:

SRC = $(wildcard src/*.cpp) \
	  $(wildcard src/components/*.cpp) \
	  $(wildcard src/componentFactory/*.cpp) \
	  $(wildcard src/terminal/*.cpp) \
	  $(wildcard src/parser/*.cpp) \
	  $(wildcard src/usage/*.cpp) \
	  $(wildcard src/circuit/*.cpp)

OBJ = $(SRC:.cpp=.o)

CPPFLAGS += -Wall -Wextra -Werror -I./include -I./include/components -I./include/terminal -I./include/parser -I./include/exceptions -I./include/usage -I./include/componentFactory -I./include/circuit

NAME = nanotekspice

all: $(NAME)

$(NAME): $(OBJ)
	g++ $(CPPFLAGS) -o $(NAME) $(OBJ)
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
