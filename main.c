#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sistema.h"

int fim_entrada = 0;

void ler_linha(char *s, int tam){
    if(fgets(s, tam, stdin) == NULL){
        s[0] = '\0';
        fim_entrada = 1;
        return;
    }
    s[strcspn(s, "\r\n")] = '\0';
}

int ler_int(){
    char linha[64];
    ler_linha(linha, 64);
    return atoi(linha);
}

int ler_tipo_instalacao(){
    int tipo;
    printf("Tipo (1-Residencial 2-Comercial 3-Industrial 4-Servico essencial): ");
    tipo = ler_int();
    if(tipo < RESIDENCIAL || tipo > SERVICO_ESSENCIAL)
        return 0;
    return tipo;
}

int ler_tipo_chamado(){
    int tipo;
    printf("Tipo (1-Fio caido 2-Poste danificado 3-Transformador com defeito 4-Falta de energia): ");
    tipo = ler_int();
    if(tipo < FIO_CAIDO || tipo > FALTA_ENERGIA)
        return 0;
    return tipo;
}

int ler_uc(){
    int uc;
    printf("UC: ");
    uc = ler_int();
    if(uc <= 0)
        printf("UC invalida.\n");
    return uc;
}

void menu_instalacoes(Sistema *s){
    int op, uc, tipo, r;
    char nome[64];
    do{
        printf("\n===== INSTALACOES =====\n");
        printf("1 - Cadastrar instalacao\n");
        printf("2 - Atualizar instalacao\n");
        printf("3 - Remover instalacao\n");
        printf("4 - Consultar instalacao pela UC\n");
        printf("5 - Listar instalacoes sem energia\n");
        printf("6 - Contar instalacoes sem energia\n");
        printf("7 - Listar instalacoes por tipo\n");
        printf("8 - Carregar instalacoes de arquivo\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        op = ler_int();
        if(fim_entrada)
            op = 0;
        switch(op){
            case 1:
                uc = ler_uc();
                if(uc <= 0)
                    break;
                printf("Nome do titular: ");
                ler_linha(nome, 64);
                if(nome[0] == '\0'){
                    printf("Nome invalido.\n");
                    break;
                }
                tipo = ler_tipo_instalacao();
                if(tipo == 0){
                    printf("Tipo invalido.\n");
                    break;
                }
                r = inserir_instalacao(s->instalacoes, uc, nome, tipo);
                if(r == 1)
                    printf("Instalacao cadastrada.\n");
                else if(r == 0)
                    printf("Ja existe uma instalacao com a UC %d.\n", uc);
                else
                    printf("Erro: memoria insuficiente.\n");
                break;
            case 2:
                uc = ler_uc();
                if(uc <= 0)
                    break;
                if(buscar_instalacao(s->instalacoes, uc) == NULL){
                    printf("Instalacao com UC %d nao encontrada.\n", uc);
                    break;
                }
                printf("Novo nome do titular (enter para manter): ");
                ler_linha(nome, 64);
                printf("Novo tipo, 0 para manter\n");
                tipo = ler_tipo_instalacao();
                atualizar_instalacao(s->instalacoes, uc, nome, tipo);
                printf("Instalacao atualizada.\n");
                break;
            case 3:
                uc = ler_uc();
                if(uc <= 0)
                    break;
                r = remover_instalacao(s->instalacoes, uc);
                if(r == 1)
                    printf("Instalacao removida.\n");
                else if(r == 0)
                    printf("Instalacao com UC %d nao encontrada.\n", uc);
                else
                    printf("A instalacao possui um chamado ativo e nao pode ser removida.\n");
                break;
            case 4:
                uc = ler_uc();
                if(uc > 0)
                    consultar_instalacao(s, uc);
                break;
            case 5:
                listar_sem_energia(s->instalacoes);
                break;
            case 6:
                printf("%d instalacao(oes) sem energia de %d cadastradas.\n", s->instalacoes->sem_energia,
                       s->instalacoes->quantidade);
                break;
            case 7:
                tipo = ler_tipo_instalacao();
                if(tipo == 0)
                    printf("Tipo invalido.\n");
                else
                    listar_por_tipo(s->instalacoes, tipo);
                break;
            case 8:
                printf("Nome do arquivo: ");
                ler_linha(nome, 64);
                r = carregar_instalacoes(s->instalacoes, nome);
                if(r < 0)
                    printf("Nao foi possivel abrir o arquivo.\n");
                else
                    printf("%d instalacao(oes) carregada(s).\n", r);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }while(op != 0);
}

void menu_abertura(Sistema *s){
    int op, uc, tipo;
    Chamado *ch;
    do{
        printf("\n===== FASE DE ABERTURA =====\n");
        printf("1 - Abrir chamado\n");
        printf("2 - Cancelar chamado\n");
        printf("3 - Consultar proximo chamado\n");
        printf("4 - Listar chamados pendentes\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        op = ler_int();
        if(fim_entrada)
            op = 0;
        switch(op){
            case 1:
                uc = ler_uc();
                if(uc <= 0)
                    break;
                tipo = ler_tipo_chamado();
                if(tipo == 0){
                    printf("Tipo invalido.\n");
                    break;
                }
                abrir_chamado(s, uc, tipo);
                break;
            case 2:
                uc = ler_uc();
                if(uc > 0)
                    cancelar_chamado(s, uc);
                break;
            case 3:
                ch = proximo_chamado(s->central);
                if(ch == NULL)
                    printf("Nao ha chamados na central.\n");
                else{
                    printf("Proximo chamado: ");
                    imprimir_chamado(ch);
                }
                break;
            case 4:
                listar_pendentes(s->central);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }while(op != 0);
}

void menu_atendimento(Sistema *s){
    int op, uc, tipo, r;
    char nome[32];
    Equipe *e;
    do{
        printf("\n===== FASE DE ATENDIMENTO =====\n");
        printf("1 - Cadastrar equipe\n");
        printf("2 - Listar equipes\n");
        printf("3 - Consultar equipe pelo nome\n");
        printf("4 - Listar equipes disponiveis\n");
        printf("5 - Listar equipes em atendimento\n");
        printf("6 - Despachar proximo chamado\n");
        printf("7 - Encerrar atendimento\n");
        printf("8 - Consultar equipe que atende uma instalacao\n");
        printf("9 - Carregar equipes de arquivo\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        op = ler_int();
        if(fim_entrada)
            op = 0;
        switch(op){
            case 1:
                printf("Nome da equipe: ");
                ler_linha(nome, 32);
                if(nome[0] == '\0'){
                    printf("Nome invalido.\n");
                    break;
                }
                printf("Tipo (1-Linha viva 2-Rede): ");
                tipo = ler_int();
                if(tipo != LINHA_VIVA && tipo != REDE){
                    printf("Tipo invalido.\n");
                    break;
                }
                r = cadastrar_equipe(s->equipes, nome, tipo);
                if(r == 1)
                    printf("Equipe cadastrada.\n");
                else if(r == 0)
                    printf("Ja existe uma equipe com esse nome.\n");
                else
                    printf("Erro: memoria insuficiente.\n");
                break;
            case 2:
                listar_equipes(s->equipes);
                break;
            case 3:
                printf("Nome da equipe: ");
                ler_linha(nome, 32);
                e = buscar_equipe(s->equipes, nome);
                if(e == NULL)
                    printf("Equipe nao encontrada.\n");
                else
                    imprimir_equipe(e);
                break;
            case 4:
                listar_disponiveis(s->equipes);
                break;
            case 5:
                listar_em_atendimento(s->equipes);
                break;
            case 6:
                despachar(s);
                break;
            case 7:
                printf("Nome da equipe: ");
                ler_linha(nome, 32);
                encerrar_atendimento(s, nome);
                break;
            case 8:
                uc = ler_uc();
                if(uc > 0)
                    equipe_da_instalacao(s, uc);
                break;
            case 9:
                printf("Nome do arquivo: ");
                ler_linha(nome, 32);
                r = carregar_equipes(s->equipes, nome);
                if(r < 0)
                    printf("Nao foi possivel abrir o arquivo.\n");
                else
                    printf("%d equipe(s) carregada(s).\n", r);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }while(op != 0);
}

void navegar_historico(Historico *h){
    Chamado *pagina = h->inicio;
    Chamado *prox;
    int num = 1;
    int total = total_paginas(h);
    char op[16];
    if(h->inicio == NULL){
        printf("O historico esta vazio.\n");
        return;
    }
    while(1){
        imprimir_pagina(pagina, num, total);
        printf("[p] proxima  [a] anterior  [s] sair: ");
        ler_linha(op, 16);
        if(fim_entrada || op[0] == 's' || op[0] == 'S')
            break;
        if(op[0] == 'p' || op[0] == 'P'){
            prox = pagina_seguinte(pagina);
            if(prox == NULL)
                printf("Voce ja esta na ultima pagina.\n");
            else{
                pagina = prox;
                num++;
            }
        } else if(op[0] == 'a' || op[0] == 'A'){
            if(num == 1)
                printf("Voce ja esta na primeira pagina.\n");
            else{
                pagina = pagina_anterior(pagina);
                num--;
            }
        } else{
            printf("Opcao invalida.\n");
        }
    }
}

void menu_historico(Sistema *s){
    int op, uc, tipo;
    char nome[32];
    do{
        printf("\n===== HISTORICO =====\n");
        printf("1 - Navegar pelo historico\n");
        printf("2 - Chamados atendidos por uma equipe\n");
        printf("3 - Chamados de uma instalacao\n");
        printf("4 - Chamados cancelados\n");
        printf("5 - Chamados por tipo\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        op = ler_int();
        if(fim_entrada)
            op = 0;
        switch(op){
            case 1:
                navegar_historico(s->historico);
                break;
            case 2:
                printf("Nome da equipe: ");
                ler_linha(nome, 32);
                historico_por_equipe(s->historico, nome);
                break;
            case 3:
                uc = ler_uc();
                if(uc > 0)
                    historico_por_instalacao(s->historico, uc);
                break;
            case 4:
                historico_cancelados(s->historico);
                break;
            case 5:
                tipo = ler_tipo_chamado();
                if(tipo == 0)
                    printf("Tipo invalido.\n");
                else
                    historico_por_tipo(s->historico, tipo);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }while(op != 0);
}

int main(int argc, char *argv[]){
    Sistema *s = criar_sistema();
    int op, r;
    if(s == NULL){
        printf("Erro ao iniciar o sistema.\n");
        return 1;
    }
    if(argc > 1){
        r = carregar_instalacoes(s->instalacoes, argv[1]);
        if(r < 0)
            printf("Nao foi possivel abrir %s.\n", argv[1]);
        else
            printf("%d instalacao(oes) carregada(s) de %s.\n", r, argv[1]);
    }
    if(argc > 2){
        r = carregar_equipes(s->equipes, argv[2]);
        if(r < 0)
            printf("Nao foi possivel abrir %s.\n", argv[2]);
        else
            printf("%d equipe(s) carregada(s) de %s.\n", r, argv[2]);
    }
    do{
        printf("\n===== CENTRAL DE DESPACHO - REDE ELETRICA =====\n");
        printf("Chamados na central: %d | Instalacoes sem energia: %d\n", s->central->quantidade,
               s->instalacoes->sem_energia);
        printf("1 - Instalacoes\n");
        printf("2 - Fase de abertura (atendente)\n");
        printf("3 - Fase de atendimento (coordenador)\n");
        printf("4 - Historico\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        op = ler_int();
        if(fim_entrada)
            op = 0;
        switch(op){
            case 1:
                menu_instalacoes(s);
                break;
            case 2:
                menu_abertura(s);
                break;
            case 3:
                menu_atendimento(s);
                break;
            case 4:
                menu_historico(s);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }while(op != 0);
    liberar_sistema(s);
    printf("Sistema encerrado.\n");
    return 0;
}
