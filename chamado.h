#ifndef CHAMADO_H
#define CHAMADO_H

#define FIO_CAIDO 1
#define POSTE_DANIFICADO 2
#define TRANSFORMADOR 3
#define FALTA_ENERGIA 4

#define ABERTO 1
#define EM_ATENDIMENTO 2
#define CONCLUIDO 3
#define CANCELADO 4

#define NUM_URGENCIAS 3

typedef struct chamado {
    int id;
    int uc;
    int tipo;
    int urgencia;
    char equipe[32];
    int status;
    struct chamado *ant;
    struct chamado *prox;
} Chamado;

typedef struct {
    Chamado *inicio[NUM_URGENCIAS];
    Chamado *fim[NUM_URGENCIAS];
    int quantidade;
} CentralChamados;

Chamado *criar_chamado(int id, int uc, int tipo, int urgencia);
CentralChamados *criar_central();
void inserir_chamado(CentralChamados *c, Chamado *ch);
void retirar_chamado(CentralChamados *c, Chamado *ch);
Chamado *proximo_chamado(CentralChamados *c);
Chamado *primeiro_da_urgencia(CentralChamados *c, int urgencia);
void listar_pendentes(CentralChamados *c);
void imprimir_chamado(Chamado *ch);
const char *nome_tipo_chamado(int tipo);
const char *nome_status_chamado(int status);
void liberar_central(CentralChamados *c);

#endif
