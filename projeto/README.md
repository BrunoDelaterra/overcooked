Caos na Cozinha

Bruno Delaterra Ignês GRR20263772


2. Descrição do jogo
O jogador inicia a partida com três vidas, tendo como objetivo alcançar 500 pontos. Entregas corretas geram pontos e bônus conforme o tempo restante, enquanto pedidos vencidos e descartes de pratos resultam em penalizações. Cada pedido vencido também ocasiona a perda de uma vida.

A partida termina quando o jogador alcança a pontuação necessária para vencer, perde todas as vidas ou decide encerrá-la voluntariamente.

- Turnos e pontuação
Cada ação movimentação, separação de ingredientes, corte, cozimento, montagem, entrega, descarte ou espera consome um turno. Consultas e entradas inválidas não consomem turnos.

Um pedido é gerado a cada três turnos, respeitando o limite de cinco pedidos pendentes. O prazo padrão é de 25 turnos a partir da chegada do pedido. Um pedido vence quando o turno atual ultrapassa seu prazo.

Pontuação
Entrega correta	+100
Bônus por turno restante	+10
Descarte de prato	-20
Pedido perdido	-50 e perda de uma vida

A pontuação não pode ficar abaixo de zero.

3. Compilação e execução
Na pasta raiz do projeto:
make para compilar
make run para executar
Também é possível executar diretamente com ./jogo.

Para remover os arquivos gerados pela compilação:
make clean
Para reproduzir uma sequência de pedidos durante os testes, pode-se utilizar uma semente fixa, com srand(42). Para partidas com semente baseada no horário, utiliza-se srand(time(NULL)).A seleção é feita no código, portanto é necessário alterar a variavel TEST_MODE para 0 e recompilar após a alteração.

O Makefile compila os módulos separadamente em arquivos .o e depois realiza a ligação. As flags utilizadas são -std=c23 -Wall -Wextra -Wpedantic -g -Iinclude. 

4. Comandos do jogo
Comando	Ação
1	Consultar pedidos
2	Consultar estoque e, na estação Estoque, separar ingredientes
3	Entregar o prato do topo da bancada (Entrega)
4	Iniciar preparação (somente na estação Estoque)
5	Cortar ingrediente (Corte)
6	Cozinhar ingrediente (Fogão)
7	Cozinhar sopa (Fogão)
8	Montar prato (Montagem)
9	Descartar prato do topo da bancada (Entrega)
w	Avançar para a próxima estação
s	Voltar para a estação anterior
a	Aguardar um turno
p	Consultar preparação ativa
0	Encerrar a partida


Para preparar um prato, selecione a receita no estoque, separe os ingredientes e execute as operações necessárias nas estações correspondentes. Após a montagem, o prato é colocado no topo da bancada. A entrega é permitida somente quando esse prato corresponde ao primeiro pedido da fila.

5. Estruturas de dados

- Lista encadeada simples

Responsável pelo gerenciamento do estoque de ingredientes. Permite armazenar, inserir, buscar, remover e atualizar a quantidade disponível de cada ingrediente. Os ingredientes com quantidade zero permanecem na lista, permitindo consultar sua indisponibilidade.

Operações:

Inicializar o estoque (startInventory);

Verificar se a lista está vazia (itsVoid);

Inserir ingredientes (addIngredient);

Buscar ingredientes (findIngredient);

Consultar o nome do ingrediente (getIngredient);

Incrementar quantidades (incrementIngredient);

Decrementar quantidades (decrementIngredient);

Remover ingredientes (removeIngredient);

Liberar a memória da lista (cleanInventory).

- Lista duplamente encadeada

Responsável pela organização das estações da cozinha: Estoque, Corte, Fogão, Montagem e Entrega.

Operações:

Inicializar as estações da cozinha (makeKitchen);

Inserir estações de forma ordenada (addStation);

Buscar estações por identificador (findStation);

Consultar o nome da estação (getStation);

Remover estações (removeStation);

Percorrer a lista nos dois sentidos;

Liberar a memória da lista (cleanKitchen).

- Pilha

Responsável pelo armazenamento dos pratos finalizados na bancada. 

Operações:

Inicializar a pilha (startStack);

Verificar se a pilha está vazia (itsVoidP);

Empilhar pratos (push);

Desempilhar pratos (pop);

Consultar o prato do topo (peek);

Liberar a memória da pilha (cleanStack).

- Fila

Responsável pelo gerenciamento dos pedidos dos clientes.

Operações:

Inicializar a fila (startQueue);

Inserir pedidos no final da fila (enqueue);

Remover o primeiro pedido (dequeue);

Consultar o primeiro pedido (front);

Percorrer os pedidos pendentes;

Calcular o prazo restante de um pedido (turnToComplete);

Liberar a memória da fila (cleanQueue).

As quatro estruturas utilizam nós alocados dinamicamente. As receitas são representadas separadamente por estruturas de C em um vetor fixo.

6. Organização e decisões de implementação
caos-na-cozinha/
├── Makefile
├── README.md
├── include/
│   ├── lista_simples.h
│   ├── lista_dupla.h
│   ├── pilha.h
│   ├── fila.h
│   ├── jogo.h
│   ├── receitas.h
│   └── interface.h
├── src/
│   ├── main.c
│   ├── lista_simples.c
│   ├── lista_dupla.c
│   ├── pilha.c
│   ├── fila.c
│   ├── jogo.c
│   ├── receitas.c
│   └── interface.c
└── tests/
    ├── teste_lista_simples.c
    ├── teste_lista_dupla.c
    ├── teste_pilha.c
    └── teste_fila.c

O estoque mantém ingredientes com quantidade zero na lista, permitindo consultar sua indisponibilidade sem remover o nó. A lista dupla mantém referências para o início e o fim, assim como a lista simples e a fila. A pilha mantém uma referência para o topo. As etapas de preparo são registradas por valores booleanos, evitando a necessidade de estruturas adicionais para cada receita.As operações de remoção da pilha e da fila devolvem o nó desconectado, a liberação fica sob responsabilidade do código que chamou a função. As funções de limpeza liberam os nós remanescentes ao final da partida.

7. Testes
Os testes utilizam a biblioteca assert e são executados com:
make test
São verificados os seguintes casos:
- Lista simples: inserção, busca, atualização de quantidades, remoção nas diferentes posições e operações com lista vazia.
- Lista dupla: inserção, busca por ID, percurso nos dois sentidos, remoção e atualização dos vizinhos.
- Pilha: empilhamento, desempilhamento, consulta ao topo, ordem LIFO e operações com pilha vazia.
- Fila: enfileiramento, desenfileiramento, consulta ao primeiro pedido, ordem FIFO, prazos e operações com fila vazia.
Análise de memória com Valgrind
Após compilar o jogo e os testes:
make
make test

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./jogo
Para verificar as quatro estruturas:

for teste in teste_lista_simples teste_lista_dupla teste_pilha teste_fila; do
    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes "./tests/$teste"
done

8. Limitações conhecidas
- Apenas uma receita pode estar em preparação simultaneamente.
- O conjunto de receitas é predefinido; não há cadastro de receitas pelo jogador.
- A quantidade de elementos no estoque não pode ser alterada durante a execução. 
- A seleção de semente fixa por alteração do código, quando utilizada, exige recompilação.
