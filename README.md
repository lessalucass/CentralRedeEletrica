# Trabalho Final - Operação Temporal: Central de Despacho da Rede Elétrica

**Algoritmos e Estruturas de Dados I**

---

## Integrantes:

- Lucas Lessa Duarte - 24105031
- [Nome e matrícula da dupla]

Professor Orientador:

- Marcelo da Silva Dias

---

## Sumário

1. [Linguagem e Requisitos](#1-linguagem-e-requisitos)
2. [Descrição dos Arquivos](#2-descrição-dos-arquivos)
3. [Como Executar o Sistema](#3-como-executar-o-sistema)
4. [Justificativa das Estruturas de Dados](#4-justificativa-das-estruturas-de-dados)
5. [Observações](#5-observações)
6. [Demonstração do Sistema](#6-demonstração-do-sistema)

---

## 1. Linguagem e Requisitos

A Central de Despacho da Rede Elétrica foi desenvolvida integralmente na linguagem **C**, com base nos requisitos de desempenho e gerenciamento de memória solicitados no enunciado.

O sistema tem o objetivo de organizar as instalações, equipes e chamados de uma distribuidora de energia elétrica, levando em consideração a urgência dos chamados e a disponibilidade das equipes, além de armazenar os atendimentos concluídos e cancelados no histórico.

Para sua utilização, são necessários:

- Compilador **GCC**, disponível no PATH (no Windows, por exemplo, MinGW-w64);
- Ferramenta **Make** para a compilação pelo Makefile no Linux/WSL;
- **Valgrind** no Linux/WSL para os testes de memória (não é necessário para executar o sistema no Windows).

---

## 2. Descrição dos Arquivos

```text
CentralRedeEletrica/
├── chamado.c / .h
├── equipe.c / .h
├── gerador.c
├── historico.c / .h
├── instalacao.c / .h
├── main.c
├── Makefile
├── README.md
├── sistema.c / .h
└── imagens/
```

### `instalacao.c` / `.h` - Módulo 1: Registro de Instalações

Gerencia o cadastro das instalações através de uma **árvore AVL**, organizada pelo número da UC, garantindo buscas, inserções e remoções em O(log n) no pior caso.

- `inserir_instalacao()` - realiza a inserção de uma instalação;
- `buscar_instalacao()` - busca uma instalação através da UC;
- `remover_instalacao()` - remove uma instalação, desde que não possua um chamado ativo;
- `atualizar_instalacao()` - permite alterar o titular e o tipo da instalação;
- `mudar_status_instalacao()` - altera o status da instalação;
- `listar_sem_energia()` / `listar_por_tipo()` - listam as instalações de acordo com o filtro solicitado;
- `carregar_instalacoes()` - cadastra as instalações presentes em um arquivo.

O balanceamento é realizado pelas funções `altura()`, `atualizar_altura()`, `fb()`, `rotacao_direita()`, `rotacao_esquerda()` e `balancear()`. A inserção e a remoção na árvore são realizadas por `inserir_avl()` e `remover_avl()`, mantendo a diferença entre as alturas das subárvores de cada nó em, no máximo, um.

### `chamado.c` / `.h` - Módulo 2: Central de Chamados

Organiza os chamados pendentes através de uma **fila de prioridade**, utilizando três filas duplamente encadeadas, sendo uma para cada nível de urgência:

- Urgência 1 - Risco à vida (fio caído);
- Urgência 2 - Serviço essencial;
- Urgência 3 - Demais casos.

Os chamados que possuem a mesma urgência respeitam a ordem de chegada na fila.

- `criar_chamado()` / `criar_central()` - inicializam os chamados e a central;
- `inserir_chamado()` - insere o chamado no final da fila correspondente;
- `retirar_chamado()` - retira o chamado da fila sem liberar sua memória;
- `proximo_chamado()` / `primeiro_da_urgencia()` - localizam o próximo chamado ou o primeiro de uma determinada urgência;
- `listar_pendentes()` - mostra os chamados aguardando atendimento;
- `imprimir_chamado()` - mostra os dados de um chamado;
- `liberar_central()` - libera a memória dos chamados pendentes e da central.

### `equipe.c` / `.h` - Módulo 3: Equipes e Despacho

É responsável pelo cadastro das equipes através de uma **Árvore Binária de Busca (ABB)**, organizada pelo nome das equipes. Conta também com duas **filas encadeadas**, uma para as equipes disponíveis de linha viva e outra para as equipes de rede.

- `criar_equipes()` - inicializa as estruturas;
- `enfileirar()` / `desenfileirar()` - realizam a inserção e retirada das equipes nas filas;
- `inserir_abb()` / `buscar_equipe()` - realizam a inserção e a busca das equipes na árvore;
- `cadastrar_equipe()` - cadastra a equipe na ABB e na fila correspondente ao seu tipo;
- `pegar_equipe_disponivel()` - retira a equipe que está há mais tempo disponível do tipo solicitado;
- `devolver_equipe()` - retorna a equipe para o final da fila após encerrar um atendimento;
- `listar_equipes()` / `listar_disponiveis()` / `listar_em_atendimento()` - consultam o estado atual das equipes;
- `carregar_equipes()` - cadastra as equipes presentes em um arquivo;
- `liberar_equipes()` - libera a memória utilizada pelo módulo.

### `historico.c` / `.h` - Módulo 4: Encerramento e Histórico

Armazena os chamados concluídos e cancelados em uma **lista duplamente encadeada**, permitindo navegar para frente e para trás pelo histórico, com até cinco chamados por página.

- `criar_historico()` - inicializa a lista;
- `registrar_historico()` - insere o chamado encerrado no final da lista, reaproveitando o próprio nó;
- `total_paginas()` / `imprimir_pagina()` - calculam a quantidade de páginas e mostram os chamados da página atual;
- `pagina_seguinte()` / `pagina_anterior()` - permitem navegar entre as páginas;
- `historico_por_equipe()` - consulta os chamados atendidos por uma equipe;
- `historico_por_instalacao()` - consulta os chamados de uma instalação;
- `historico_cancelados()` - mostra os chamados cancelados;
- `historico_por_tipo()` - consulta os chamados de um determinado tipo;
- `liberar_historico()` - libera a memória utilizada pelo histórico.

### `sistema.c` / `.h`

Módulo que junta as estruturas dos quatro módulos, sendo responsável pelas operações que necessitam da comunicação entre eles:

- `criar_sistema()` - inicializa todas as estruturas;
- `calcular_urgencia()` / `equipe_necessaria()` - identificam a urgência do chamado e o tipo de equipe necessário;
- `abrir_chamado()` - verifica a existência de um chamado ativo, calcula a urgência e realiza a abertura do chamado;
- `cancelar_chamado()` - retira o chamado da central e encaminha para o histórico;
- `despachar()` - encaminha o chamado para uma equipe adequada e disponível;
- `encerrar_atendimento()` - registra o chamado no histórico, restaura o status de energia e devolve a equipe para a fila;
- `equipe_da_instalacao()` / `consultar_instalacao()` - realizam consultas referentes à instalação e ao seu chamado ativo;
- `liberar_sistema()` - libera a memória utilizada pelos módulos.

### `main.c`

Menu principal do sistema, que junta todos os módulos e permite ao usuário realizar as operações através do terminal:

- `ler_linha()` / `ler_int()` - funções utilizadas para a leitura dos dados;
- `menu_instalacoes()` / `menu_abertura()` / `menu_atendimento()` / `menu_historico()` - submenus de cada módulo;
- `main()` - inicializa o sistema, exibe o menu principal em loop e libera a memória ao encerrar o programa.

### `gerador.c`

Responsável pela geração dos dados fictícios utilizados nos testes. A quantidade de instalações, equipes e solicitações de chamados pode ser informada pelo usuário, assim como uma semente para repetir a geração dos dados.

São gerados três arquivos:

- `instalacoes.txt` - contém a UC, titular e tipo das instalações;
- `equipes.txt` - contém o nome e tipo das equipes;
- `comandos.txt` - contém uma sequência de comandos para testar as operações do sistema.

### `Makefile`

Responsável pela compilação do projeto utilizando as opções `-Wall` e `-Wextra` do GCC, gerando os executáveis `central` e `gerador`. Também permite executar testes, verificar a memória e remover arquivos compilados.

---

## 3. Como Executar o Sistema

### 3.1. Requisitos mínimos

É necessário possuir o GCC instalado. No Windows, pode ser utilizado o GCC do MinGW-w64, configurado no PATH. No Linux ou Ubuntu pelo WSL, também é possível utilizar o Makefile. O Valgrind é necessário apenas para os testes de memória.

### 3.2. Compilação e execução no Windows

Abra o PowerShell na pasta do projeto e verifique se o GCC está disponível:

```powershell
gcc --version
```

Para compilar o sistema e o gerador:

```powershell
gcc -Wall -Wextra -g main.c instalacao.c chamado.c equipe.c historico.c sistema.c -o central.exe
gcc -Wall -Wextra -g gerador.c -o gerador.exe
```

Para executar o sistema:

```powershell
.\central.exe
```

Não é necessário utilizar o Ubuntu, o Make ou o Valgrind para essa forma de execução.

### 3.3. Compilação e execução no Linux

No Linux ou no Ubuntu pelo WSL, abra o terminal na pasta do projeto e execute:

```bash
make
./central
```

### 3.4. Geração de dados fictícios

Para gerar um milhão de instalações, dez equipes e duzentas solicitações de abertura de chamados, execute os comandos abaixo de acordo com o sistema operacional.

**Windows (PowerShell):**

```powershell
.\gerador.exe 1000000 10 200
.\central.exe instalacoes.txt equipes.txt
```

Para executar automaticamente os comandos gerados no Windows, utilize o Prompt de Comando através do PowerShell:

```powershell
cmd /c "central.exe instalacoes.txt equipes.txt < comandos.txt > saida.txt"
```

**Linux/WSL:**

```bash
./gerador 1000000 10 200
./central instalacoes.txt equipes.txt
```

Para executar também a sequência de comandos gerada:

```bash
./central instalacoes.txt equipes.txt < comandos.txt
```

### 3.5. Testes com Valgrind (Linux/WSL)

Para realizar o teste automático com os dados definidos no Makefile:

```bash
make teste
```

Para verificar possíveis erros e vazamentos de memória:

```bash
make valgrind
```

Para remover os arquivos compilados pelo Makefile:

```bash
make clean
```

---

## 4. Justificativa das Estruturas de Dados

O projeto exige o uso de pelo menos quatro estruturas de dados diferentes, entre as estudadas durante a disciplina. Foram utilizadas as seguintes:

- **Árvore AVL** - mantém as instalações organizadas pelo número da UC, garantindo busca, inserção e remoção em O(log n) no pior caso. Escolhemos essa estrutura devido à grande quantidade de instalações que o sistema precisa armazenar;
- **Fila de prioridade** - como existem apenas três níveis de urgência, utilizamos três filas, facilitando o controle da ordem de chegada. A inserção, consulta do próximo chamado e retirada de um chamado por seu ponteiro possuem complexidade O(1);
- **Árvore Binária de Busca (ABB)** - permite cadastrar e buscar as equipes pelo nome, além de listá-las em ordem alfabética através do percurso em ordem. Como são poucas equipes, optamos por uma árvore sem balanceamento, cuja busca pode chegar a O(n) no pior caso;
- **Filas encadeadas (FIFO)** - organizam as equipes disponíveis de acordo com a ordem em que ficaram disponíveis. Quando uma equipe encerra um atendimento, retorna ao final da sua fila;
- **Lista duplamente encadeada** - permite inserir chamados no final do histórico e navegar nos dois sentidos, além de percorrer a lista para realizar as consultas solicitadas no enunciado.

---

## 5. Observações

### 5.1. Decisões tomadas durante o desenvolvimento

- Cada instalação pode possuir apenas um chamado ativo;
- Caso o cliente informe a existência de um fio caído e já possua um chamado pendente de outro tipo, o chamado existente é atualizado para urgência 1 e colocado no final da fila correspondente;
- Chamados de fio caído são atendidos pelas equipes de linha viva, enquanto os demais são atendidos pelas equipes de rede;
- Caso não exista uma equipe adequada para o primeiro chamado de uma urgência, o sistema verifica o primeiro chamado dos níveis seguintes, respeitando a ordem das filas;
- Caso nenhuma equipe adequada esteja disponível, os chamados permanecem aguardando na central;
- Apenas chamados que ainda não foram despachados podem ser cancelados;
- A alteração do tipo de uma instalação não modifica a urgência de um chamado já aberto;
- Instalações com chamados ativos não podem ser removidas;
- A UC deve ser um número inteiro positivo;
- Não foi implementada a remoção de equipes, pois não foi solicitada no enunciado;
- Os dados são mantidos em memória durante a execução do programa.

### 5.2. Gerenciamento de memória

Cada instalação, equipe e chamado é alocado apenas uma vez. Quando um chamado sai da central e vai para o atendimento ou histórico, são alterados os ponteiros, sem a necessidade de copiar ou alocar novamente o chamado. O mesmo acontece com as equipes quando saem ou retornam para as filas de disponibilidade. Na remoção de um nó da AVL com dois filhos, a função `retirar_menor()` permite reaproveitar o próprio sucessor, preservando seu endereço sem copiar seus dados.

Para verificar o gerenciamento de memória, realizamos testes utilizando o **Valgrind** com 100.000 instalações, 10 equipes e 200 solicitações de abertura de chamados. Após a padronização da indentação e a retirada dos arquivos que não eram utilizados pelo Makefile, compilamos novamente o projeto sem erros ou avisos e repetimos o teste.

Resultados obtidos no último teste:

- Quantidade de alocações: 100.149;
- Quantidade de liberações: 100.149;
- Total de memória alocada: 11.227.464 bytes;
- Memória não liberada: 0 bytes;
- Erros encontrados: 0.

Nos dois testes, toda a memória alocada foi liberada e não foram detectados erros de memória. A quantidade de alocações variou entre as execuções devido aos dados aleatórios gerados. A captura de tela da seção 6.8 corresponde ao primeiro teste, com 100.154 alocações e 100.154 liberações.

### 5.3. Observações gerais

- A instalação guarda um ponteiro para seu chamado ativo, evitando a criação de chamados duplicados sem precisar percorrer as filas da central;
- A quantidade de instalações sem energia fica armazenada em um contador, permitindo a consulta em O(1);
- As instalações são listadas em ordem crescente de UC através do percurso em ordem da AVL;
- Foram implementadas as quatro consultas estratégicas ao histórico;
- As estruturas foram implementadas sem utilizar bibliotecas prontas de estruturas de dados.

### 5.4. Dúvidas levadas ao professor

- Durante o desenvolvimento do trabalho, tivemos dificuldade em definir quais estruturas de dados seriam mais adequadas para cada módulo, levando em consideração a complexidade das operações e a quantidade de dados que o sistema precisa armazenar;
- Caso não exista uma equipe disponível para atender o chamado de maior urgência, se é possível realizar o despacho de um chamado de menor urgência;
- A possibilidade de alterar a urgência de um chamado já aberto, caso o cliente informe a existência de um fio caído;
- Se o cancelamento de um chamado pode ser realizado apenas antes de seu despacho;
- Se os dados precisam permanecer armazenados após o encerramento do programa ou apenas durante a sua execução.

---

## 6. Demonstração do Sistema

Abaixo estão algumas imagens referentes aos testes realizados durante a execução do sistema, demonstrando o funcionamento dos módulos, desde o cadastro das instalações até o encerramento dos chamados e a consulta ao histórico.

<details>
<summary><b>6.1. Menu Principal</b></summary>

Menu principal do sistema, onde o usuário pode acessar os quatro módulos e visualizar os contadores.

![Menu principal](imagens/menu.png)

</details>

<details>
<summary><b>6.2. Registro de Instalações</b></summary>

Cadastro de instalações através da UC, nome do titular e tipo da instalação.

![Cadastro de instalações](imagens/instalando.png)

Consulta das instalações residenciais, apresentadas em ordem crescente de UC.

![Listagem de instalações](imagens/instalacoes.png)

Validação de uma UC inválida.

![Validação da UC](imagens/validacao.png)

</details>

<details>
<summary><b>6.3. Central de Chamados</b></summary>

Abertura de chamados, onde a urgência é definida automaticamente.

![Abertura de chamados](imagens/abertura.png)

Listagem dos chamados pendentes, separados pelos níveis de urgência e respeitando a ordem de chegada dentro de cada fila.

![Central de chamados](imagens/chamado.png)

</details>

<details>
<summary><b>6.4. Cadastro e Disponibilidade das Equipes</b></summary>

Cadastro de uma equipe de linha viva.

![Cadastro de equipes](imagens/cadastro_equipes.png)

Listagem das equipes disponíveis, separadas por tipo e organizadas pela ordem de disponibilidade.

![Equipes disponíveis](imagens/equipes.png)

</details>

<details>
<summary><b>6.5. Despacho e Atendimento</b></summary>

Despacho de um chamado de urgência 1 para uma equipe de linha viva.

![Despacho de chamado](imagens/despacho.png)

Consulta das equipes em atendimento.

![Equipes em atendimento](imagens/atendimento.png)

</details>

<details>
<summary><b>6.6. Encerramento e Cancelamento de Chamados</b></summary>

Encerramento de um atendimento, fazendo com que a equipe responsável volte a ficar disponível.

![Encerramento de atendimento](imagens/encerramento.png)

Cancelamento de um chamado através da UC da instalação.

![Cancelamento de chamado](imagens/cancelamento.png)

</details>

<details>
<summary><b>6.7. Histórico de Chamados</b></summary>

Consulta ao histórico, mostrando quatro chamados concluídos e um cancelado, respeitando o limite de cinco chamados por página.

![Histórico de chamados](imagens/historico.png)

</details>

<details>
<summary><b>6.8. Teste com Valgrind</b></summary>

Captura do primeiro teste realizado com 100.000 instalações, 10 equipes e 200 solicitações de abertura de chamados. Nesse teste, foram registradas 100.154 alocações e 100.154 liberações, sem erros ou vazamentos de memória detectados. O teste realizado após a formatação do código também apresentou zero erros e zero bytes não liberados, conforme os resultados da seção 5.2.

![Resultado do Valgrind](imagens/valgrind.png)

</details>
