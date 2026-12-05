# Operação Temporal — Central de Despacho

## Compilar e executar
Em um terminal Linux, dentro desta pasta:

    make
    ./central

Para testar com dados fictícios:

    ./gerador 20 | ./central

Para verificar memória (com Valgrind instalado):

    ./gerador 20 > entrada.txt
    valgrind --leak-check=full --error-exitcode=1 ./central < entrada.txt

`make clean` remove os executáveis e objetos.

## Estruturas utilizadas
- AVL: cadastro de instalações, chave UC. Busca, inserção e remoção O(log n); percurso O(n). A remoção com dois filhos desloca o nó sucessor, sem copiar a instalação.
- Heap mínimo: chamados pendentes, comparando urgência e número de chegada. Consulta à raiz O(1), remoção e ajuste O(log n). Inserção O(log n) amortizado; redimensionamento eventual O(n). Cada chamado guarda seu índice para cancelamento direto após localizar a UC.
- Filas FIFO: uma para cada tipo de equipe. Entrada e saída O(1). A equipe que termina volta ao fim. Cadastro de equipes em lista simples, busca por nome O(e), pois são poucas equipes.
- Lista duplamente encadeada: histórico, inclusão no fim O(1), página seguinte/anterior O(1) (cinco passos no máximo), consultas O(h).

## Decisões em pontos não definidos
- Fio caído exige linha viva; os demais tipos exigem equipe de rede. Não há substituição entre tipos.
- Sem equipe adequada para o primeiro chamado, ele permanece na central e o operador pode executar outros comandos. Não ultrapassamos o chamado prioritário.
- Uma UC pode ter somente um chamado ativo, aberto ou em atendimento. Após concluir ou cancelar, pode abrir outro.
- Cancelamento permitido tanto pendente quanto em atendimento; neste último caso a equipe também é liberada.
- UC é imutável; titular e tipo podem ser atualizados. Urgência já definida na abertura não muda. Status de energia é automático.
- Não removemos instalações com chamado ativo. Histórico conserva a UC numérica mesmo após remoção. Listagem de pendentes mostra a disposição do heap, não uma lista totalmente ordenada.
- Dados ficam em memória durante a execução; não foi solicitada persistência em disco. Os nomes do gerador são fictícios.
- Status da equipe é representado pelo ponteiro atual: NULL significa disponível.

## Dúvidas a discutir com o professor
Ainda não há registro de perguntas efetivamente feitas ao professor. Confirmar as decisões acima, especialmente a correspondência tipo de chamado/equipe, a política quando falta equipe e o cancelamento durante atendimento. Atualizar esta seção com as respostas reais antes da entrega.

## Organização e memória
central.h define entidades e interfaces; avl.c cuida da árvore; estruturas.c implementa heap, filas e histórico; main.c integra as operações e o menu; gerador.c cria uma sequência de comandos de teste.
Cada entidade é alocada uma vez. Os próprios campos de ligação são usados nas estruturas; o heap guarda ponteiros. Um chamado passa do heap para a equipe ou histórico sem nova alocação. Ao sair, são liberados os chamados pendentes, os em atendimento, o histórico, as equipes e a árvore. O vetor do heap também é liberado.
