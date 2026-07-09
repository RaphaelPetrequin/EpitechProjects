##
## EPITECH PROJECT, 2025
## glados
## File description:
## Makefile
##

EXEC = glados

STACKPROJET = glados

# Detect if running inside Docker (CI)
ifeq ($(shell test -f /.dockerenv && echo yes),yes)
    STACK_FLAGS = --allow-different-user --fast
	STACK_ROOT := $(CURDIR)/.stack
	STACK_FLAGS += --stack-root=$(STACK_ROOT)
else
    STACK_FLAGS = --allow-different-user
endif

all: $(EXEC)

$(EXEC):
	stack build $(STACK_FLAGS)
	@BINPATH=$(shell stack path --local-install-root $(STACK_FLAGS))/bin/$(STACKPROJET)-exe; \
	if [ -f "$$BINPATH" ]; then \
		cp $$BINPATH $(EXEC); \
	else \
		echo "Error: $$BINPATH not found!"; \
		exit 1; \
	fi

clean:
	stack clean $(STACK_FLAGS)

fclean: clean
	stack clean $(STACK_FLAGS) --full
	rm -f $(EXEC)
	rm -rf *.cabal

re: fclean all

run_tests:
	stack test $(STACK_FLAGS) --coverage

generate_report:
	stack hpc report --all --destdir test/coverage

tests_run: fclean run_tests generate_report

# CI target: reuses Docker cached dependencies, fast
ci:
	stack build $(STACK_FLAGS) --only-configure
	stack test $(STACK_FLAGS) --coverage
	- stack hpc report --all --destdir test/coverage

copy_bins:
	stack build $(STACK_FLAGS) --copy-bins

silent: STACK_FLAGS += --silent
silent: re

.PHONY: all clean fclean re tests_run silent ci copy_bins
