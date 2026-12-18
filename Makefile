CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=gnu11
SRC = src/main.c src/arrays.c src/shell.c

all: hw17

hw17: $(SRC) $(wildcard src/*.h)
	$(CC) $(CFLAGS) -o hw17 $(SRC)

clean:
	rm -f hw17 shell_results.csv

.PHONY: all clean
