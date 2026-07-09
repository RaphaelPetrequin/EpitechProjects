##
## EPITECH PROJECT, 2025
## Rush1/Bonus
## File description:
## Makefile
##

.SILENT:

EXECUTABLE = pushswap

SOURCES = pushswap.hs ../src/operation.hs

GHC = ghc

# GHC_FLAGS = -Wall -O2

all: $(EXECUTABLE)

$(EXECUTABLE): $(SOURCES)
	$(GHC) $(GHC_FLAGS) -o $(EXECUTABLE) $(SOURCES)

clean:
	rm -f ../src/*.hi ../src/*.o *.hi *.o

fclean: clean
	rm -f $(EXECUTABLE)

re: fclean all

.PHONY: all clean fclean re
