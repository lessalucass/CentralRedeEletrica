#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "equipe.h"

Equipes *criar_equipes() {
    Equipes *eq = malloc(sizeof(Equipes));
    if (eq == NULL)
        return NULL;
    eq->raiz = NULL;
    eq->linha_viva.inicio = NULL;
    eq->linha_viva.fim = NULL;
    eq->linha_viva.quantidade = 0;
    eq->rede.inicio = NULL;
    eq->rede.fim = NULL;
    eq->rede.quantidade = 0;
    eq->quantidade = 0;
    return eq;
}

static FilaEquipes *fila_do_tipo(Equipes *eq, int tipo) {
    if (tipo == LINHA_VIVA)
        return &eq->linha_viva;
    return &eq->rede;
}

static void enfileirar(FilaEquipes *f, Equipe *e) {
    e->prox = NULL;
    if (f->fim == NULL)
        f->inicio = e;
    else
        f->fim->prox = e;
    f->fim = e;
    f->quantidade++;
}

static Equipe *desenfileirar(FilaEquipes *f) {
    Equipe *e = f->inicio;
    if (e == NULL)
        return NULL;
    f->inicio = e->prox;
    if (f->inicio == NULL)
        f->fim = NULL;
    e->prox = NULL;
    f->quantidade--;
    return e;
}

static Equipe *inserir_abb(Equipe *raiz, Equipe *nova) {
    if (raiz == NULL)
        return nova;
    if (strcmp(nova->nome, raiz->nome) < 0)
        raiz->esq = inserir_abb(raiz->esq, nova);
    else
        raiz->dir = inserir_abb(raiz->dir, nova);
    return raiz;
}

Equipe *buscar_equipe(Equipes *eq, char *nome) {
    Equipe *aux = eq->raiz;
    int cmp;
    while (aux != NULL) {
        cmp = strcmp(nome, aux->nome);
        if (cmp == 0)
            return aux;
        if (cmp < 0)
            aux = aux->esq;
        else
            aux = aux->dir;
    }
    return NULL;
}

int cadastrar_equipe(Equipes *eq, char *nome, int tipo) {
    Equipe *nova;
    if (buscar_equipe(eq, nome) != NULL)
        return 0;
    nova = malloc(sizeof(Equipe));
    if (nova == NULL)
        return -1;
    strncpy(nova->nome, nome, 31);
    nova->nome[31] = '\0';
    nova->tipo = tipo;
    nova->status = DISPONIVEL;
    nova->chamado = NULL;
    nova->prox = NULL;
    nova->esq = NULL;
    nova->dir = NULL;
    eq->raiz = inserir_abb(eq->raiz, nova);
    enfileirar(fila_do_tipo(eq, tipo), nova);
    eq->quantidade++;
    return 1;
}

int tem_equipe_disponivel(Equipes *eq, int tipo) {
    return fila_do_tipo(eq, tipo)->inicio != NULL;
}

Equipe *pegar_equipe_disponivel(Equipes *eq, int tipo) {
    Equipe *e = desenfileirar(fila_do_tipo(eq, tipo));
    if (e != NULL)
        e->status = OCUPADA;
    return e;
}

void devolver_equipe(Equipes *eq, Equipe *e) {
    e->status = DISPONIVEL;
    e->chamado = NULL;
    enfileirar(fila_do_tipo(eq, e->tipo), e);
}

const char *nome_tipo_equipe(int tipo) {
    if (tipo == LINHA_VIVA)
        return "Linha viva";
    return "Rede";
}

void imprimir_equipe(Equipe *e) {
    printf("%s | %s | %s", e->nome, nome_tipo_equipe(e->tipo),
           e->status == DISPONIVEL ? "Disponivel" : "Em atendimento");
    if (e->chamado != NULL)
        printf(" | chamado #%d (UC %d, %s)", e->chamado->id, e->chamado->uc,
               nome_tipo_chamado(e->chamado->tipo));
    printf("\n");
}

static void em_ordem(Equipe *raiz, int so_ocupadas, int *cont) {
    if (raiz == NULL)
        return;
    em_ordem(raiz->esq, so_ocupadas, cont);
    if (!so_ocupadas || raiz->status == OCUPADA) {
        imprimir_equipe(raiz);
        (*cont)++;
    }
    em_ordem(raiz->dir, so_ocupadas, cont);
}

void listar_equipes(Equipes *eq) {
    int cont = 0;
    if (eq->raiz == NULL) {
        printf("Nenhuma equipe cadastrada.\n");
        return;
    }
    em_ordem(eq->raiz, 0, &cont);
    printf("Total: %d equipe(s).\n", cont);
}

void listar_em_atendimento(Equipes *eq) {
    int cont = 0;
    em_ordem(eq->raiz, 1, &cont);
    if (cont == 0)
        printf("Nenhuma equipe em atendimento.\n");
    else
        printf("Total: %d equipe(s) em atendimento.\n", cont);
}

static void imprimir_fila(FilaEquipes *f) {
    int pos = 1;
    Equipe *aux = f->inicio;
    if (aux == NULL)
        printf("  (nenhuma)\n");
    while (aux != NULL) {
        printf("  %d. %s\n", pos, aux->nome);
        pos++;
        aux = aux->prox;
    }
}

void listar_disponiveis(Equipes *eq) {
    printf("Linha viva (%d disponivel(is)):\n", eq->linha_viva.quantidade);
    imprimir_fila(&eq->linha_viva);
    printf("Rede (%d disponivel(is)):\n", eq->rede.quantidade);
    imprimir_fila(&eq->rede);
}

int carregar_equipes(Equipes *eq, char *arquivo) {
    FILE *f = fopen(arquivo, "r");
    char linha[100];
    char nome[32];
    int tipo, cont = 0;
    if (f == NULL)
        return -1;
    while (fgets(linha, sizeof(linha), f) != NULL) {
        if (sscanf(linha, "%31[^;];%d", nome, &tipo) != 2)
            continue;
        if (tipo != LINHA_VIVA && tipo != REDE)
            continue;
        if (cadastrar_equipe(eq, nome, tipo) == 1)
            cont++;
    }
    fclose(f);
    return cont;
}

static void liberar_abb(Equipe *raiz) {
    if (raiz == NULL)
        return;
    liberar_abb(raiz->esq);
    liberar_abb(raiz->dir);
    if (raiz->chamado != NULL)
        free(raiz->chamado);
    free(raiz);
}

void liberar_equipes(Equipes *eq) {
    liberar_abb(eq->raiz);
    free(eq);
}
