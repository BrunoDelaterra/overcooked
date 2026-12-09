#ifndef LISTA_DUPLA_H
#define LISTA_DUPLA_H

// Tipos de estacoes
enum StationType{
    Estoque,
    Corte,
    Fogão,
    Montagem,
    Entrega
};

// Dados da estacao
struct station{
    int id;
    enum StationType type;
};

// No da lista duplamente encadeada
struct nodeL2{
    struct station station;
    struct nodeL2 *next;
    struct nodeL2 *previous;
};

// Estrutura da lista
struct list{
    struct nodeL2 *head;
    struct nodeL2 *tail;
};

// Retorna o nome da estacao
char *getStation(enum StationType type);

// Adiciona uma estacao ordenada pelo ID
void addStation(struct list *kitchen, struct nodeL2 *station);

// Remove uma estacao
void removeStation(struct list *kitchen, struct nodeL2 *station);

// Inicializa as cinco estacoes da cozinha
bool makeKitchen(struct list *kitchen);

struct nodeL2 *findStation(struct list *kitchen, int id);

void cleanKitchen(struct list *kitchen);

#endif