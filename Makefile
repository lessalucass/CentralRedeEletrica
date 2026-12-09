CC = gcc
CFLAGS = -Wall -Wextra -g
OBJS = main.o instalacao.o chamado.o equipe.o historico.o sistema.o

all: central gerador

central: $(OBJS)
	$(CC) $(CFLAGS) -o central $(OBJS)

gerador: gerador.c
	$(CC) $(CFLAGS) -o gerador gerador.c

main.o: main.c sistema.h instalacao.h chamado.h equipe.h historico.h
	$(CC) $(CFLAGS) -c main.c

instalacao.o: instalacao.c instalacao.h chamado.h
	$(CC) $(CFLAGS) -c instalacao.c

chamado.o: chamado.c chamado.h
	$(CC) $(CFLAGS) -c chamado.c

equipe.o: equipe.c equipe.h chamado.h
	$(CC) $(CFLAGS) -c equipe.c

historico.o: historico.c historico.h chamado.h
	$(CC) $(CFLAGS) -c historico.c

sistema.o: sistema.c sistema.h instalacao.h chamado.h equipe.h historico.h
	$(CC) $(CFLAGS) -c sistema.c

dados: gerador
	./gerador 100000 10 200

run: central
	./central instalacoes.txt equipes.txt

teste: central dados
	./central instalacoes.txt equipes.txt < comandos.txt > saida.txt

valgrind: central dados
	valgrind --leak-check=full --show-leak-kinds=all ./central instalacoes.txt equipes.txt < comandos.txt > saida.txt

clean:
	rm -f *.o central gerador saida.txt

.PHONY: all dados run teste valgrind clean
