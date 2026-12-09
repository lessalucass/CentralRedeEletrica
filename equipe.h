#ifndef EQUIPE_H
#define EQUIPE_H

#include "chamado.h"

#define LINHA_VIVA 1
#define REDE 2

#define DISPONIVEL 1
#define OCUPADA 2

typedef struct equipe {
    char nome[32];
    int tipo;
    int status;
    Chamado *chamado;
    struct equipe *prox;
    struct equipe *esq;
    struct equipe *dir;
} Equipe;

typedef struct {
    Equipe *inicio;
    Equipe *fim;
    int quantidade;
} FilaEquipes;

typedef struct {
    Equipe *raiz;
    FilaEquipes linha_viva;
    FilaEquipes rede;
    int quantidade;
} Equipes;

Equipes *criar_equipes();
int cadastrar_equipe(Equipes *eq, char *nome, int tipo);
Equipe *buscar_equipe(Equipes *eq, char *nome);
Equipe *pegar_equipe_disponivel(Equipes *eq, int tipo);
void devolver_equipe(Equipes *eq, Equipe *e);
int tem_equipe_disponivel(Equipes *eq, int tipo);
void imprimir_equipe(Equipe *e);
void listar_equipes(Equipes *eq);
void listar_disponiveis(Equipes *eq);
void listar_em_atendimento(Equipes *eq);
const char *nome_tipo_equipe(int tipo);
int carregar_equipes(Equipes *eq, char *arquivo);
void liberar_equipes(Equipes *eq);

#endif
