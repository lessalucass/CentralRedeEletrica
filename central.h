#ifndef CENTRAL_H
#define CENTRAL_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Chamado Chamado;
typedef struct Instalacao {
 int uc, tipo, energia, altura;
 char titular[80];
 Chamado *ativo;
 struct Instalacao *esq,*dir;
} Instalacao;
typedef struct Equipe {
 char nome[80]; int tipo;
 Chamado *atual;
 struct Equipe *prox, *fila;
} Equipe;
struct Chamado {
 int uc,tipo,urgencia,status;
 unsigned long ordem;
 char equipe[80];
 size_t indice;
 Chamado *ant,*prox;
};
typedef struct { Chamado **v; size_t n,cap; } Heap;
typedef struct { Equipe *inicio,*fim; } Fila;
typedef struct { Chamado *inicio,*fim; } Historico;
Instalacao *buscar(Instalacao *r,int uc);
Instalacao *inserir(Instalacao *r,Instalacao *p);
Instalacao *remover(Instalacao *r,int uc);
void listar(Instalacao *r,int filtro,int *total);
void liberar_arvore(Instalacao *r);
int heap_inserir(Heap *h,Chamado *c);
Chamado *heap_remover(Heap *h,size_t i);
void enfileirar(Fila *f,Equipe *e);
Equipe *desenfileirar(Fila *f);
void historico_add(Historico *h,Chamado *c);
void mostrar_chamado(Chamado *c);
void navegar(Historico *h);
void consultar_historico(Historico *h,int filtro,int valor,const char *nome);
void liberar_historico(Historico *h);
#endif
