CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
.PHONY: all clean teste
all: central gerador
central: main.o avl.o estruturas.o
	$(CC) $(CFLAGS) -o $@ $^
main.o avl.o estruturas.o: central.h
gerador: gerador.c
	$(CC) $(CFLAGS) -o $@ $<
teste: all
	./gerador 20 | ./central
clean:
	rm -f *.o central gerador
