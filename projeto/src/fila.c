#include "fila.h"
#include <stdio.h>
#include <stdlib.h>



void startQueue(struct queue *queue){
    queue->head = NULL;
    queue->tail = NULL;
}

int turnToComplete(int turnNow, int turnPast){
    return (25 - (turnNow - turnPast));
}

void enqueue(struct queue *queue, struct nodeF *plate){
    plate->next = NULL;

    // Fila vazia
    if(queue->head == NULL){
        queue->head = plate;
        queue->tail = plate;
    }

    else{
        queue->tail->next = plate;
        queue->tail = plate;
    }
}

struct nodeF *dequeue(struct queue *queue){
    if(queue->head == NULL)
        return NULL;

    struct nodeF *aux = queue->head;

    queue->head = aux->next;

    if(queue->head == NULL)
        queue->tail = NULL;

    aux->next = NULL;

    return aux;
}

struct nodeF *front(struct queue *queue){
    return queue->head;
}

void cleanQueue(struct queue *queue){
    while(queue->head != NULL){
        free(dequeue(queue));
    }
}

