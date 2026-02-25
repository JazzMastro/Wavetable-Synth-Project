all:
	CC = gcc
CFLAGS = $(shell pkg-config --cflags sdl3)
LDFLAGS = $(shell pkg-config --libs sdl3)

main: main.c
	$(CC) main.c -o main $(CFLAGS) $(LDFLAGS)