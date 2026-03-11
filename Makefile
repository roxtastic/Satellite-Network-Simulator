CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

SRC = main.c tree.c
OBJ = $(SRC:.c=.o)
EXEC = tema2

.PHONY: all clean run build

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)

run: $(EXEC)
	./$(EXEC) -c1 input.txt output.txt

build: all
