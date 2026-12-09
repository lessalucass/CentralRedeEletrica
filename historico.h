#ifndef HISTORICO_H
#define HISTORICO_H

#include "chamado.h"

#define TAM_PAGINA 5

typedef struct{
    Chamado *inicio;
    Chamado *fim;
    int quantidade;
} Historico;

Historico *criar_historico();
void registrar_historico(Historico *h, Chamado *ch);
void imprimir_pagina(Chamado *inicio, int pagina, int total);
Chamado *pagina_seguinte(Chamado *inicio);
Chamado *pagina_anterior(Chamado *inicio);
int total_paginas(Historico *h);
void historico_por_equipe(Historico *h, char *nome);
void historico_por_instalacao(Historico *h, int uc);
void historico_cancelados(Historico *h);
void historico_por_tipo(Historico *h, int tipo);
void liberar_historico(Historico *h);

#endif