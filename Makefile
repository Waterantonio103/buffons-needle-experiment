#Copied from ai, this is just a file to simplify compiling my code

CC = gcc
CFLAGS = -Wall -Wextra -g 

.PHONY: run test clean

run:
	$(CC) $(CFLAGS) main.c lib/lib.c -o main -lm
	PATH="$(CURDIR)/.venv/bin:$$PATH" ./main

test:
	$(CC) $(CFLAGS) lib_tests.c lib.c Unity/src/unity.c -IUnity/src -o tests -lm
	./tests

clean:
	rm -f main tests
