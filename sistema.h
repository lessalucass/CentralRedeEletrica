#ifndef SISTEMA_H
#define SISTEMA_H

#include "instalacao.h"
#include "chamado.h"
#include "equipe.h"
#include "historico.h"

typedef struct {
    ArvoreInstalacoes *instalacoes;
    CentralChamados *central;
    Equipes *equipes;
    Historico *historico;
    int proximo_id;
} Sistema;

Sistema *criar_sistema();
void abrir_chamado(Sistema *s, int uc, int tipo);
void cancelar_chamado(Sistema *s, int uc);
void despachar(Sistema *s);
void encerrar_atendimento(Sistema *s, char *nome_equipe);
void equipe_da_instalacao(Sistema *s, int uc);
void consultar_instalacao(Sistema *s, int uc);
void liberar_sistema(Sistema *s);

#endif
