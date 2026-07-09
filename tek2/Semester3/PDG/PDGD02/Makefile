##
## EPITECH PROJECT, 2025
## B-PDG-300-STG-3-1-PDGD02-raphael.petrequin
## File description:
## Makefile
##

# Binary name
BINARY = doop

# Rules
all: $(BINARY)

$(BINARY): DoOp.hs
	ghc $(GHC_FLAGS) -o $(BINARY) DoOp.hs

clean:
	rm -f *.hi *.o

fclean: clean
	rm -f $(BINARY)

re: fclean all

# Mark these rules as non-file targets
.PHONY: all clean fclean re

.SILENT: all clean fclean re
