#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "historico.h"

Historico *criar_historico() {
    Historico *h = malloc(sizeof(Historico));
    if (h == NULL)
        return NULL;
    h->inicio = NULL;
    h->fim = NULL;
    h->quantidade = 0;
    return h;
}

void registrar_historico(Historico *h, Chamado *ch) {
    ch->prox = NULL;
    ch->ant = h->fim;
    if (h->fim == NULL)
        h->inicio = ch;
    else
        h->fim->prox = ch;
    h->fim = ch;
    h->quantidade++;
}

int total_paginas(Historico *h) {
    return (h->quantidade + TAM_PAGINA - 1) / TAM_PAGINA;
}

void imprimir_pagina(Chamado *inicio, int pagina, int total) {
    int i = 0;
    printf("\n--- Historico: pagina %d de %d ---\n", pagina, total);
    while (inicio != NULL && i < TAM_PAGINA) {
        imprimir_chamado(inicio);
        inicio = inicio->prox;
        i++;
    }
}

Chamado *pagina_seguinte(Chamado *inicio) {
    int i;
    for (i = 0; i < TAM_PAGINA && inicio != NULL; i++)
        inicio = inicio->prox;
    return inicio;
}

Chamado *pagina_anterior(Chamado *inicio) {
    int i;
    for (i = 0; i < TAM_PAGINA && inicio != NULL && inicio->ant != NULL; i++)
        inicio = inicio->ant;
    return inicio;
}

void historico_por_equipe(Historico *h, char *nome) {
    int cont = 0;
    Chamado *aux;
    for (aux = h->inicio; aux != NULL; aux = aux->prox) {
        if (strcmp(aux->equipe, nome) == 0) {
            imprimir_chamado(aux);
            cont++;
        }
    }
    printf("Total: %d chamado(s) atendido(s) por %s.\n", cont, nome);
}

void historico_por_instalacao(Historico *h, int uc) {
    int cont = 0;
    Chamado *aux;
    for (aux = h->inicio; aux != NULL; aux = aux->prox) {
        if (aux->uc == uc) {
            imprimir_chamado(aux);
            cont++;
        }
    }
    printf("Total: %d chamado(s) da UC %d.\n", cont, uc);
}

void historico_cancelados(Historico *h) {
    int cont = 0;
    Chamado *aux;
    for (aux = h->inicio; aux != NULL; aux = aux->prox) {
        if (aux->status == CANCELADO) {
            imprimir_chamado(aux);
            cont++;
        }
    }
    printf("Total: %d chamado(s) cancelado(s).\n", cont);
}

void historico_por_tipo(Historico *h, int tipo) {
    int cont = 0;
    Chamado *aux;
    for (aux = h->inicio; aux != NULL; aux = aux->prox) {
        if (aux->tipo == tipo) {
            imprimir_chamado(aux);
            cont++;
        }
    }
    printf("Total: %d chamado(s) do tipo %s.\n", cont, nome_tipo_chamado(tipo));
}

void liberar_historico(Historico *h) {
    Chamado *aux = h->inicio, *prox;
    while (aux != NULL) {
        prox = aux->prox;
        free(aux);
        aux = prox;
    }
    free(h);
}
