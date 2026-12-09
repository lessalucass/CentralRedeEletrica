#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sistema.h"

Sistema *criar_sistema() {
    Sistema *s = malloc(sizeof(Sistema));
    if (s == NULL)
        return NULL;
    s->instalacoes = criar_arvore();
    s->central = criar_central();
    s->equipes = criar_equipes();
    s->historico = criar_historico();
    s->proximo_id = 1;
    if (s->instalacoes == NULL || s->central == NULL || s->equipes == NULL || s->historico == NULL) {
        liberar_sistema(s);
        return NULL;
    }
    return s;
}

static int calcular_urgencia(Instalacao *inst, int tipo) {
    if (tipo == FIO_CAIDO)
        return 1;
    if (inst->tipo == SERVICO_ESSENCIAL)
        return 2;
    return 3;
}

static int equipe_necessaria(int tipo_chamado) {
    if (tipo_chamado == FIO_CAIDO)
        return LINHA_VIVA;
    return REDE;
}

void abrir_chamado(Sistema *s, int uc, int tipo) {
    Instalacao *inst = buscar_instalacao(s->instalacoes, uc);
    Chamado *ch;
    if (inst == NULL) {
        printf("Instalacao com UC %d nao encontrada.\n", uc);
        return;
    }
    if (inst->chamado != NULL) {
        ch = inst->chamado;
        if (ch->status == ABERTO && tipo == FIO_CAIDO && ch->tipo != FIO_CAIDO) {
            retirar_chamado(s->central, ch);
            ch->tipo = FIO_CAIDO;
            ch->urgencia = 1;
            inserir_chamado(s->central, ch);
            printf("A solicitacao ja estava aberta (chamado #%d), mas foi atualizada para fio caido (urgencia 1).\n", ch->id);
            return;
        }
        printf("Sua solicitacao ja foi aberta: chamado #%d (%s, %s).\n", ch->id,
               nome_tipo_chamado(ch->tipo), nome_status_chamado(ch->status));
        return;
    }
    ch = criar_chamado(s->proximo_id, uc, tipo, calcular_urgencia(inst, tipo));
    if (ch == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return;
    }
    s->proximo_id++;
    inserir_chamado(s->central, ch);
    inst->chamado = ch;
    mudar_status_instalacao(s->instalacoes, inst, SEM_ENERGIA);
    printf("Chamado #%d aberto para a UC %d (urgencia %d).\n", ch->id, uc, ch->urgencia);
}

void cancelar_chamado(Sistema *s, int uc) {
    Instalacao *inst = buscar_instalacao(s->instalacoes, uc);
    Chamado *ch;
    if (inst == NULL) {
        printf("Instalacao com UC %d nao encontrada.\n", uc);
        return;
    }
    ch = inst->chamado;
    if (ch == NULL) {
        printf("A UC %d nao possui chamado aberto.\n", uc);
        return;
    }
    if (ch->status != ABERTO) {
        printf("O chamado #%d ja esta em atendimento pela %s e nao pode ser cancelado.\n", ch->id, ch->equipe);
        return;
    }
    retirar_chamado(s->central, ch);
    ch->status = CANCELADO;
    inst->chamado = NULL;
    mudar_status_instalacao(s->instalacoes, inst, COM_ENERGIA);
    registrar_historico(s->historico, ch);
    printf("Chamado #%d cancelado.\n", ch->id);
}

void despachar(Sistema *s) {
    int u;
    Chamado *ch;
    Equipe *e;
    if (s->central->quantidade == 0) {
        printf("Nao ha chamados na central.\n");
        return;
    }
    for (u = 1; u <= NUM_URGENCIAS; u++) {
        ch = primeiro_da_urgencia(s->central, u);
        if (ch == NULL)
            continue;
        e = pegar_equipe_disponivel(s->equipes, equipe_necessaria(ch->tipo));
        if (e == NULL) {
            printf("Chamado #%d (urgencia %d) aguardando equipe de %s.\n", ch->id, u,
                   nome_tipo_equipe(equipe_necessaria(ch->tipo)));
            continue;
        }
        retirar_chamado(s->central, ch);
        ch->status = EM_ATENDIMENTO;
        strcpy(ch->equipe, e->nome);
        e->chamado = ch;
        printf("Chamado #%d (UC %d, %s) despachado para a %s.\n", ch->id, ch->uc,
               nome_tipo_chamado(ch->tipo), e->nome);
        return;
    }
    printf("Nenhum chamado pode ser despachado agora: nao ha equipe adequada disponivel.\n");
}

void encerrar_atendimento(Sistema *s, char *nome_equipe) {
    Equipe *e = buscar_equipe(s->equipes, nome_equipe);
    Chamado *ch;
    Instalacao *inst;
    if (e == NULL) {
        printf("Equipe \"%s\" nao encontrada.\n", nome_equipe);
        return;
    }
    if (e->chamado == NULL) {
        printf("A %s nao esta em atendimento.\n", e->nome);
        return;
    }
    ch = e->chamado;
    ch->status = CONCLUIDO;
    inst = buscar_instalacao(s->instalacoes, ch->uc);
    if (inst != NULL) {
        inst->chamado = NULL;
        mudar_status_instalacao(s->instalacoes, inst, COM_ENERGIA);
    }
    registrar_historico(s->historico, ch);
    devolver_equipe(s->equipes, e);
    printf("Chamado #%d concluido. %s disponivel novamente.\n", ch->id, e->nome);
}

void equipe_da_instalacao(Sistema *s, int uc) {
    Instalacao *inst = buscar_instalacao(s->instalacoes, uc);
    if (inst == NULL) {
        printf("Instalacao com UC %d nao encontrada.\n", uc);
        return;
    }
    if (inst->chamado == NULL)
        printf("A UC %d nao possui chamado ativo.\n", uc);
    else if (inst->chamado->status == ABERTO)
        printf("O chamado #%d da UC %d ainda esta na fila, sem equipe.\n", inst->chamado->id, uc);
    else
        printf("O chamado #%d da UC %d esta sendo atendido pela %s.\n", inst->chamado->id, uc,
               inst->chamado->equipe);
}

void consultar_instalacao(Sistema *s, int uc) {
    Instalacao *inst = buscar_instalacao(s->instalacoes, uc);
    if (inst == NULL) {
        printf("Instalacao com UC %d nao encontrada.\n", uc);
        return;
    }
    imprimir_instalacao(inst);
    if (inst->chamado != NULL) {
        printf("Chamado ativo: ");
        imprimir_chamado(inst->chamado);
    }
}

void liberar_sistema(Sistema *s) {
    if (s->central != NULL)
        liberar_central(s->central);
    if (s->equipes != NULL)
        liberar_equipes(s->equipes);
    if (s->historico != NULL)
        liberar_historico(s->historico);
    if (s->instalacoes != NULL)
        liberar_arvore(s->instalacoes);
    free(s);
}
