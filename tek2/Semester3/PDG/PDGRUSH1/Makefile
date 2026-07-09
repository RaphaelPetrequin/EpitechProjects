##
## EPITECH PROJECT, 2025
## Rush1
## File description:
## Makefile
##

.SILENT:

EXECUTABLE = pushswap_checker

SOURCES = src/pushswapChecker.hs src/operation.hs

GHC = ghc

# GHC_FLAGS = -Wall -O2

all: $(EXECUTABLE)

$(EXECUTABLE): $(SOURCES)
	$(GHC) $(GHC_FLAGS) -o $(EXECUTABLE) $(SOURCES)

clean:
	rm -f src/*.hi src/*.o

fclean: clean
	rm -f $(EXECUTABLE)

runtests:
	./tests/pushswapCheckerTests.sh

re: fclean all

.PHONY: all clean fclean runtests re
