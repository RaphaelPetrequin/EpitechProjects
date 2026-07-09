##
## EPITECH PROJECT, 2025
## B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
## File description:
## Makefile
##

.SILENT:

.PHONY: all clean fclean re

NAME = StupidUnitConverter
SRC = StupidUnitConverter.cpp
OBJ = $(SRC:.cpp=.o)
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
