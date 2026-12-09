#ifndef INSTALACAO_H
#define INSTALACAO_H

#include "chamado.h"

#define RESIDENCIAL 1
#define COMERCIAL 2
#define INDUSTRIAL 3
#define SERVICO_ESSENCIAL 4

#define SEM_ENERGIA 0
#define COM_ENERGIA 1


typedef struct instalacao {
    int uc;
    char titular[64];
    int tipo;
    int status;
    Chamado *chamado;
    struct instalacao *esq;
    struct instalacao *dir;
    int altura;
} Instalacao;

typedef struct {
    Instalacao *raiz;
    int quantidade;
    int sem_energia;
} ArvoreInstalacoes;

ArvoreInstalacoes *criar_arvore(void);
int inserir_instalacao(ArvoreInstalacoes *t, int uc, char *titular, int tipo);
Instalacao *buscar_instalacao(ArvoreInstalacoes *t, int uc);
int remover_instalacao(ArvoreInstalacoes *t, int uc);
int atualizar_instalacao(ArvoreInstalacoes *t, int uc, char *titular, int tipo);
void mudar_status_instalacao(ArvoreInstalacoes *t, Instalacao *inst, int status);
void imprimir_instalacao(Instalacao *inst);
void listar_sem_energia(ArvoreInstalacoes *t);
void listar_por_tipo(ArvoreInstalacoes *t, int tipo);
const char *nome_tipo_instalacao(int tipo);
int carregar_instalacoes(ArvoreInstalacoes *t, char *arquivo);
void liberar_arvore(ArvoreInstalacoes *t);

#endif
