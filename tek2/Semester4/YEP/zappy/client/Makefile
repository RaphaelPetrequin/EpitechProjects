##
## EPITECH PROJECT, 2025
## Untitled (Workspace)
## File description:
## Makefile
##

CC = gcc
CFLAGS = -Wall -Wextra
TARGET = test_client
SOURCE = test_client_simple.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)

re: clean all

.PHONY: all clean re
