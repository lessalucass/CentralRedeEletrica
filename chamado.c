#include <stdio.h>
#include <stdlib.h>
#include "chamado.h"

Chamado *criar_chamado(int id, int uc, int tipo, int urgencia) {
    Chamado *ch = malloc(sizeof(Chamado));
    if (ch == NULL)
        return NULL;
    ch->id = id;
    ch->uc = uc;
    ch->tipo = tipo;
    ch->urgencia = urgencia;
    ch->equipe[0] = '\0';
    ch->status = ABERTO;
    ch->ant = NULL;
    ch->prox = NULL;
    return ch;
}

CentralChamados *criar_central() {
    int i;
    CentralChamados *c = malloc(sizeof(CentralChamados));
    if (c == NULL)
        return NULL;
    for (i = 0; i < NUM_URGENCIAS; i++) {
        c->inicio[i] = NULL;
        c->fim[i] = NULL;
    }
    c->quantidade = 0;
    return c;
}

void inserir_chamado(CentralChamados *c, Chamado *ch) {
    int i = ch->urgencia - 1;
    ch->prox = NULL;
    ch->ant = c->fim[i];
    if (c->fim[i] == NULL)
        c->inicio[i] = ch;
    else
        c->fim[i]->prox = ch;
    c->fim[i] = ch;
    c->quantidade++;
}

void retirar_chamado(CentralChamados *c, Chamado *ch) {
    int i = ch->urgencia - 1;
    if (ch->ant == NULL)
        c->inicio[i] = ch->prox;
    else
        ch->ant->prox = ch->prox;
    if (ch->prox == NULL)
        c->fim[i] = ch->ant;
    else
        ch->prox->ant = ch->ant;
    ch->ant = NULL;
    ch->prox = NULL;
    c->quantidade--;
}

Chamado *proximo_chamado(CentralChamados *c) {
    int i;
    for (i = 0; i < NUM_URGENCIAS; i++) {
        if (c->inicio[i] != NULL)
            return c->inicio[i];
    }
    return NULL;
}

Chamado *primeiro_da_urgencia(CentralChamados *c, int urgencia) {
    if (urgencia < 1 || urgencia > NUM_URGENCIAS)
        return NULL;
    return c->inicio[urgencia - 1];
}

void listar_pendentes(CentralChamados *c) {
    int i;
    Chamado *aux;
    const char *nomes[NUM_URGENCIAS] = {"1 - Risco a vida", "2 - Servico essencial", "3 - Demais casos"};
    if (c->quantidade == 0) {
        printf("Nenhum chamado pendente.\n");
        return;
    }
    for (i = 0; i < NUM_URGENCIAS; i++) {
        printf("\n[Urgencia %s]\n", nomes[i]);
        aux = c->inicio[i];
        if (aux == NULL)
            printf("  (vazio)\n");
        while (aux != NULL) {
            printf("  ");
            imprimir_chamado(aux);
            aux = aux->prox;
        }
    }
    printf("\nTotal de chamados pendentes: %d\n", c->quantidade);
}

const char *nome_tipo_chamado(int tipo) {
    switch (tipo) {
    case FIO_CAIDO:
        return "Fio caido";
    case POSTE_DANIFICADO:
        return "Poste danificado";
    case TRANSFORMADOR:
        return "Transformador com defeito";
    case FALTA_ENERGIA:
        return "Falta de energia";
    }
    return "Desconhecido";
}

const char *nome_status_chamado(int status) {
    switch (status) {
    case ABERTO:
        return "Aberto";
    case EM_ATENDIMENTO:
        return "Em atendimento";
    case CONCLUIDO:
        return "Concluido";
    case CANCELADO:
        return "Cancelado";
    }
    return "Desconhecido";
}

void imprimir_chamado(Chamado *ch) {
    printf("#%d | UC %d | %s | urgencia %d | equipe: %s | %s\n", ch->id, ch->uc,
           nome_tipo_chamado(ch->tipo), ch->urgencia,
           ch->equipe[0] == '\0' ? "-" : ch->equipe, nome_status_chamado(ch->status));
}

void liberar_central(CentralChamados *c) {
    int i;
    Chamado *aux, *prox;
    for (i = 0; i < NUM_URGENCIAS; i++) {
        aux = c->inicio[i];
        while (aux != NULL) {
            prox = aux->prox;
            free(aux);
            aux = prox;
        }
    }
    free(c);
}
