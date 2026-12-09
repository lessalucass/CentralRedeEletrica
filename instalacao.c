#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "instalacao.h"

static int altura(Instalacao *no) {
    return no == NULL ? 0 : no->altura;
}

static void atualizar_altura(Instalacao *no) {
    int e = altura(no->esq), d = altura(no->dir);
    no->altura = 1 + (e > d ? e : d);
}

static int fb(Instalacao *no) {
    return altura(no->esq) - altura(no->dir);
}

static Instalacao *rotacao_direita(Instalacao *no) {
    Instalacao *filho = no->esq;
    no->esq = filho->dir;
    filho->dir = no;
    atualizar_altura(no);
    atualizar_altura(filho);
    return filho;
}

static Instalacao *rotacao_esquerda(Instalacao *no) {
    Instalacao *filho = no->dir;
    no->dir = filho->esq;
    filho->esq = no;
    atualizar_altura(no);
    atualizar_altura(filho);
    return filho;
}

static Instalacao *balancear(Instalacao *no) {
    atualizar_altura(no);
    if (fb(no) > 1) {
        if (fb(no->esq) < 0)
            no->esq = rotacao_esquerda(no->esq);
        return rotacao_direita(no);
    }
    if (fb(no) < -1) {
        if (fb(no->dir) > 0)
            no->dir = rotacao_direita(no->dir);
        return rotacao_esquerda(no);
    }
    return no;
}

ArvoreInstalacoes *criar_arvore(void) {
    ArvoreInstalacoes *t = malloc(sizeof(ArvoreInstalacoes));
    if (t == NULL)
        return NULL;
    t->raiz = NULL;
    t->quantidade = 0;
    t->sem_energia = 0;
    return t;
}

Instalacao *buscar_instalacao(ArvoreInstalacoes *t, int uc) {
    Instalacao *aux = t->raiz;
    while (aux != NULL) {
        if (uc == aux->uc)
            return aux;
        if (uc < aux->uc)
            aux = aux->esq;
        else
            aux = aux->dir;
    }
    return NULL;
}

static Instalacao *inserir_avl(Instalacao *raiz, Instalacao *nova) {
    if (raiz == NULL)
        return nova;
    if (nova->uc < raiz->uc)
        raiz->esq = inserir_avl(raiz->esq, nova);
    else
        raiz->dir = inserir_avl(raiz->dir, nova);
    return balancear(raiz);
}

int inserir_instalacao(ArvoreInstalacoes *t, int uc, char *titular, int tipo) {
    Instalacao *nova;
    if (uc <= 0 || buscar_instalacao(t, uc) != NULL)
        return 0;
    nova = malloc(sizeof(Instalacao));
    if (nova == NULL)
        return -1;
    nova->uc = uc;
    strncpy(nova->titular, titular, 63);
    nova->titular[63] = '\0';
    nova->tipo = tipo;
    nova->status = COM_ENERGIA;
    nova->chamado = NULL;
    nova->esq = NULL;
    nova->dir = NULL;
    nova->altura = 1;
    t->raiz = inserir_avl(t->raiz, nova);
    t->quantidade++;
    return 1;
}

/* Retira o menor no da subarvore, sem liberar nem copiar seus dados. */
static Instalacao *retirar_menor(Instalacao *raiz, Instalacao **menor) {
    if (raiz->esq == NULL) {
        *menor = raiz;
        return raiz->dir;
    }
    raiz->esq = retirar_menor(raiz->esq, menor);
    return balancear(raiz);
}

static Instalacao *remover_avl(Instalacao *raiz, int uc) {
    Instalacao *substituto, *direita;
    if (raiz == NULL)
        return NULL;
    if (uc < raiz->uc)
        raiz->esq = remover_avl(raiz->esq, uc);
    else if (uc > raiz->uc)
        raiz->dir = remover_avl(raiz->dir, uc);
    else {
        if (raiz->esq == NULL || raiz->dir == NULL) {
            substituto = raiz->esq != NULL ? raiz->esq : raiz->dir;
            free(raiz);
            return substituto;
        }
        /* Move o proprio sucessor para preservar seu endereco e chamado. */
        direita = retirar_menor(raiz->dir, &substituto);
        substituto->esq = raiz->esq;
        substituto->dir = direita;
        free(raiz);
        raiz = substituto;
    }
    return balancear(raiz);
}

int remover_instalacao(ArvoreInstalacoes *t, int uc) {
    Instalacao *inst = buscar_instalacao(t, uc);
    if (inst == NULL)
        return 0;
    if (inst->chamado != NULL)
        return -1;
    if (inst->status == SEM_ENERGIA)
        t->sem_energia--;
    t->raiz = remover_avl(t->raiz, uc);
    t->quantidade--;
    return 1;
}

int atualizar_instalacao(ArvoreInstalacoes *t, int uc, char *titular, int tipo) {
    Instalacao *inst = buscar_instalacao(t, uc);
    if (inst == NULL)
        return 0;
    if (titular[0] != '\0') {
        strncpy(inst->titular, titular, 63);
        inst->titular[63] = '\0';
    }
    if (tipo >= RESIDENCIAL && tipo <= SERVICO_ESSENCIAL)
        inst->tipo = tipo;
    return 1;
}

void mudar_status_instalacao(ArvoreInstalacoes *t, Instalacao *inst, int status) {
    if (inst->status == status)
        return;
    if (status == SEM_ENERGIA)
        t->sem_energia++;
    else
        t->sem_energia--;
    inst->status = status;
}

const char *nome_tipo_instalacao(int tipo) {
    switch (tipo) {
    case RESIDENCIAL:
        return "Residencial";
    case COMERCIAL:
        return "Comercial";
    case INDUSTRIAL:
        return "Industrial";
    case SERVICO_ESSENCIAL:
        return "Servico essencial";
    }
    return "Desconhecido";
}

void imprimir_instalacao(Instalacao *inst) {
    printf("UC %d | %s | %s | %s\n", inst->uc, inst->titular, nome_tipo_instalacao(inst->tipo),
           inst->status == COM_ENERGIA ? "Com energia" : "Sem energia");
}

static void listar_avl(Instalacao *no, int tipo, int *cont) {
    if (no == NULL)
        return;
    listar_avl(no->esq, tipo, cont);
    if ((tipo == 0 && no->status == SEM_ENERGIA) ||
        (tipo != 0 && no->tipo == tipo)) {
        imprimir_instalacao(no);
        (*cont)++;
    }
    listar_avl(no->dir, tipo, cont);
}

void listar_sem_energia(ArvoreInstalacoes *t) {
    int cont = 0;
    listar_avl(t->raiz, 0, &cont);
    printf("Total: %d instalacao(oes) sem energia.\n", cont);
}

void listar_por_tipo(ArvoreInstalacoes *t, int tipo) {
    int cont = 0;
    listar_avl(t->raiz, tipo, &cont);
    printf("Total: %d instalacao(oes) do tipo %s.\n", cont, nome_tipo_instalacao(tipo));
}

int carregar_instalacoes(ArvoreInstalacoes *t, char *arquivo) {
    FILE *f = fopen(arquivo, "r");
    char linha[200];
    char titular[64];
    int uc, tipo, cont = 0;
    if (f == NULL)
        return -1;
    while (fgets(linha, sizeof(linha), f) != NULL) {
        if (sscanf(linha, "%d;%63[^;];%d", &uc, titular, &tipo) != 3)
            continue;
        if (uc <= 0 || tipo < RESIDENCIAL || tipo > SERVICO_ESSENCIAL)
            continue;
        if (inserir_instalacao(t, uc, titular, tipo) == 1)
            cont++;
    }
    fclose(f);
    return cont;
}

static void liberar_nos(Instalacao *no) {
    if (no == NULL)
        return;
    liberar_nos(no->esq);
    liberar_nos(no->dir);
    free(no);
}

void liberar_arvore(ArvoreInstalacoes *t) {
    liberar_nos(t->raiz);
    free(t);
}
