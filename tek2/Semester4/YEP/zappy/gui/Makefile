##
## EPITECH PROJECT, 2024
## zappy_gui
## File description:
## Makefile
##

.SILENT:

BUILD_DIR = build
NAME = zappy_gui

all: $(NAME)

$(NAME):
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake .. > /dev/null
	cd $(BUILD_DIR) && cmake --build . > /dev/null
	cp $(BUILD_DIR)/$(NAME) . > /dev/null 2>&1 || true
	echo "[✔] - Build complete: $(NAME)"

clean:
	rm -rf $(BUILD_DIR)/*
	rm -f $(NAME)
	echo "[✔] - Clean complete"

fclean: clean
	rm -rf $(BUILD_DIR)
	echo "[✔] - Full clean complete"

re: fclean all

.PHONY: all clean fclean re
