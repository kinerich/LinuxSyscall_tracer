CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude

TARGET = monitor 

# Automatically pick up all .c files in src/ and functions/
SRC = $(wildcard src/*.c functions/*.c)
OBJ = $(SRC:.c=.o)

.PHONY: all clean

all: $(TARGET) compile_commands.json

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Generic pattern rule: any .c -> .o in the same directory
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Generate compile_commands.json (used by clangd and editors)
compile_commands.json: $(TARGET)
	bear -- make clean $(TARGET)

clean:
	rm -f $(OBJ) $(TARGET) compile_commands.json
