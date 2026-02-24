CC      ?= gcc
CFLAGS  ?= -std=c17 -Wall -Wextra -Wpedantic -O2
LDFLAGS ?=
INCLUDES = -Iinclude

SRC = src/main.c src/shell_loop.c src/parser.c src/commands_basic.c src/commands_system.c src/history.c src/utils.c

OBJ = $(SRC:.c=.o)
BIN = eafitos

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ) $(BIN)

run: $(BIN)
	./$(BIN)

.PHONY: all clean run