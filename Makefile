CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

SRC = src/main.c src/allocator.c

TARGET = allocator

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)