##
## EPITECH PROJECT, 2024
## zappy_gui
## File description:
## Makefile
##

.SILENT:

BUILD_DIR = build

GUINAME = zappy_gui

gui:
	$(MAKE) -C gui --no-print-directory re
	if  [[ ! -x gui/$(GUINAME) ]]; then \
		echo "Error: zappy_gui not found"; \
		exit 1; \
	else \
		cp gui/$(GUINAME) $(GUINAME); \
	fi

SERVERNAME = zappy_server

server:
	$(MAKE) -C server --no-print-directory re
	if  [[ ! -x server/$(SERVERNAME) ]]; then \
		echo "Error: zappy_server not found"; \
		exit 1; \
	else \
		cp server/$(SERVERNAME) $(SERVERNAME); \
	fi

IANAME = zappy_ia

ia:
	if  [[ ! -x ia/zappy_ia ]]; then \
		echo "Error: zappy_ia not found"; \
		exit 1; \
	else \
		cp ia/$(IANAME) $(IANAME); \
	fi

all: gui server ia
	@echo "All components built successfully."

clean:
	$(MAKE) clean -C gui --no-print-directory
	$(MAKE) clean -C server --no-print-directory
	rm -rf build/

fclean: clean
	rm -rf $(GUINAME)
	$(MAKE) fclean -C gui --no-print-directory
	rm -rf $(SERVERNAME)
	$(MAKE) fclean -C server --no-print-directory
	rm -rf $(IANAME)
	rm -rf build/
	rm -rf lib/*.so

re: fclean
	$(MAKE) all

tests_script: re
	if [ -f ./tests/start_test.sh ]; then \
		clear; \
		./tests/start_test.sh; \
	else \
		echo "No tester file in this repo"; \
		exit 0; \
	fi

.PHONY: all clean fclean re tests_scripts gui server ia
