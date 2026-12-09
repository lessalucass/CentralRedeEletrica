#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const char *nomes[] = {"Ana", "Bruno", "Carla", "Diego", "Eduarda", "Felipe", "Gabriela", "Henrique",
                       "Isadora", "Joao", "Larissa", "Marcos", "Natalia", "Otavio", "Paula", "Rafael",
                       "Sabrina", "Tiago", "Vanessa", "William"};
const char *sobrenomes[] = {"Silva", "Souza", "Oliveira", "Pereira", "Costa", "Rodrigues", "Almeida",
                            "Nunes", "Lima", "Carvalho", "Ribeiro", "Martins", "Rocha", "Barbosa",
                            "Fagundes", "Machado", "Teixeira", "Moreira", "Vieira", "Schmidt"};
const char *comercios[] = {"Mercado", "Padaria", "Farmacia", "Loja", "Restaurante", "Oficina"};
const char *industrias[] = {"Metalurgica", "Frigorifico", "Curtume", "Fabrica de Moveis", "Laticinios"};
const char *essenciais[] = {"Hospital", "Posto de Saude", "Bomba d'agua", "Semaforo", "Escola", "Delegacia"};

int sortear(int n) {
    return rand() % n;
}

int main(int argc, char *argv[]) {
    int n_inst = 10000, n_equipes = 10, n_chamados = 100;
    int i, j, tipo, r, aux, sorteio;
    int *ucs, *ordem;
    FILE *f;

    if (argc > 1)
        n_inst = atoi(argv[1]);
    if (argc > 2)
        n_equipes = atoi(argv[2]);
    if (argc > 3)
        n_chamados = atoi(argv[3]);
    if (argc > 4)
        srand(atoi(argv[4]));
    else
        srand(time(NULL));

    if (n_inst <= 0 || n_inst > 100000000 || n_equipes <= 0 || n_chamados < 0) {
        printf("Uso: %s [instalacoes] [equipes] [chamados] [semente]\n", argv[0]);
        return 1;
    }

    ucs = malloc(n_inst * sizeof(int));
    ordem = malloc(n_equipes * sizeof(int));
    if (ucs == NULL || ordem == NULL) {
        printf("Erro de memoria.\n");
        free(ucs);
        free(ordem);
        return 1;
    }

    f = fopen("instalacoes.txt", "w");
    if (f == NULL) {
        printf("Erro ao criar instalacoes.txt\n");
        free(ucs);
        free(ordem);
        return 1;
    }
    for (i = 0; i < n_inst; i++) {
        ucs[i] = 100000000 + i * 10 + sortear(10);
        r = sortear(100);
        if (r < 80)
            tipo = 1;
        else if (r < 90)
            tipo = 2;
        else if (r < 95)
            tipo = 3;
        else
            tipo = 4;
        fprintf(f, "%d;", ucs[i]);
        if (tipo == 1)
            fprintf(f, "%s %s", nomes[sortear(20)], sobrenomes[sortear(20)]);
        else if (tipo == 2)
            fprintf(f, "%s %s", comercios[sortear(6)], sobrenomes[sortear(20)]);
        else if (tipo == 3)
            fprintf(f, "%s %s", industrias[sortear(5)], sobrenomes[sortear(20)]);
        else
            fprintf(f, "%s %s %d", essenciais[sortear(6)], sobrenomes[sortear(20)], sortear(100));
        fprintf(f, ";%d\n", tipo);
    }
    fclose(f);

    for (i = 0; i < n_equipes; i++)
        ordem[i] = i + 1;
    for (i = n_equipes - 1; i > 0; i--) {
        j = sortear(i + 1);
        aux = ordem[i];
        ordem[i] = ordem[j];
        ordem[j] = aux;
    }

    f = fopen("equipes.txt", "w");
    if (f == NULL) {
        printf("Erro ao criar equipes.txt\n");
        free(ucs);
        free(ordem);
        return 1;
    }
    for (i = 0; i < n_equipes; i++)
        fprintf(f, "Equipe %02d;%d\n", ordem[i], ordem[i] % 3 == 0 ? 1 : 2);
    fclose(f);

    f = fopen("comandos.txt", "w");
    if (f == NULL) {
        printf("Erro ao criar comandos.txt\n");
        free(ucs);
        free(ordem);
        return 1;
    }
    sorteio = n_chamados < n_inst ? n_chamados : n_inst;
    if (sorteio == 0)
        sorteio = 1;
    fprintf(f, "2\n");
    for (i = 0; i < n_chamados; i++) {
        r = sortear(100);
        if (r < 15)
            tipo = 1;
        else if (r < 30)
            tipo = 2;
        else if (r < 45)
            tipo = 3;
        else
            tipo = 4;
        fprintf(f, "1\n%d\n%d\n", ucs[sortear(sorteio)], tipo);
    }
    fprintf(f, "3\n4\n");
    for (i = 0; i < n_chamados / 10; i++)
        fprintf(f, "2\n%d\n", ucs[sortear(sorteio)]);
    fprintf(f, "0\n3\n");
    for (j = 0; j < 3; j++) {
        for (i = 0; i < n_equipes + 2; i++)
            fprintf(f, "6\n");
        fprintf(f, "5\n4\n");
        for (i = 0; i < n_equipes; i++)
            fprintf(f, "7\nEquipe %02d\n", i + 1);
    }
    fprintf(f, "6\n6\n5\n0\n");
    fprintf(f, "1\n5\n6\n0\n");
    fprintf(f, "4\n1\np\np\na\np\np\np\ns\n4\n5\n1\n2\nEquipe 01\n0\n");
    fprintf(f, "0\n");
    fclose(f);

    printf("Arquivos gerados: instalacoes.txt (%d), equipes.txt (%d), comandos.txt (%d chamados)\n",
           n_inst, n_equipes, n_chamados);
    free(ucs);
    free(ordem);
    return 0;
}
