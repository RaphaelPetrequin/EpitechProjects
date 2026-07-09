##
## EPITECH PROJECT, 2025
## functionalProgramming
## File description:
## Makefile
##

STACK := stack path --local-install-root --stack-yaml "./stack.yaml"
BINNAME = imageCompressor
BINPATH := $(shell $(STACK))/bin/"$(BINNAME)-exe"

all: build copy

build:
	@echo "Building the Haskell project using stack..."
	@stack build

copy:
	@echo "Copying the binary to the root directory..."
	@cp $(BINPATH) $(BINNAME)

clean:
	@echo "Cleaning the project..."
	@stack clean

fclean: clean
	@echo "Removing the binary from the root..."
	@rm -f $(BINNAME)

re: fclean build copy

test:
	@echo "Running tests..."
	@stack test

run_tests:
	stack test --coverage

generate_report:
	stack hpc report --all --destdir test/coverage

tests_run: re run_tests generate_report

.PHONY: all build copy clean fclean re test run_tests generate_report tests_run
