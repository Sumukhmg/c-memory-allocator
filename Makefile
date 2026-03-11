CC=gcc
CFLAGS=-Wall -O2

all:
	$(CC) allocator.c test.c -o allocator

run:
	./allocator

