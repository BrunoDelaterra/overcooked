#ifndef FILA_H
#define FILA_H

#include "receitas.h"

// Estrutura do pedido
struct request{
    int id;
    enum RecipeType plate;
    int turn;
};

// No da fila
struct nodeF{
    struct request request;
    struct nodeF *next;
};

// Estrutura da fila
struct queue{
    struct nodeF *head;
    struct nodeF *tail;
};

// Prototipos
void startQueue(struct queue *queue);

int turnToComplete(int turnNow, int turnPast);

void enqueue(struct queue *queue, struct nodeF *plate);

struct nodeF *dequeue(struct queue *queue);

struct nodeF *front(struct queue *queue);

void cleanQueue(struct queue *queue);

#endif