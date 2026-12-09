#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "fila.h"

int main(void){

    struct queue queue;

    startQueue(&queue);

    // Teste 1: fila vazia
    assert(queue.head == NULL);
    assert(queue.tail == NULL);
    assert(front(&queue) == NULL);
    struct nodeF *empty = dequeue(&queue);
    assert(empty == NULL);

    printf("[OK] Fila vazia\n");

    // Cria tres pedidos
    struct nodeF *p1 = malloc(sizeof(struct nodeF));
    struct nodeF *p2 = malloc(sizeof(struct nodeF));
    struct nodeF *p3 = malloc(sizeof(struct nodeF));

    assert(p1 != NULL);
    assert(p2 != NULL);
    assert(p3 != NULL);

    p1->request.id = 1;
    p1->request.plate = Hamburguer;
    p1->request.turn = 0;

    p2->request.id = 2;
    p2->request.plate = Salada;
    p2->request.turn = 3;

    p3->request.id = 3;
    p3->request.plate = Sopa;
    p3->request.turn = 6;

    // Teste 2: enfileirar
    enqueue(&queue, p1);

    assert(queue.head == p1);
    assert(queue.tail == p1);

    enqueue(&queue, p2);
    enqueue(&queue, p3);

    assert(queue.head == p1);
    assert(queue.tail == p3);
    assert(p1->next == p2);
    assert(p2->next == p3);
    assert(p3->next == NULL);

    printf("[OK] Enfileiramento\n");

    // Teste 3: consultar primeiro
    assert(front(&queue) == p1);
    assert(queue.head == p1);

    printf("[OK] Consulta do primeiro pedido\n");

    // Teste 4: desenfileirar respeitando FIFO
    struct nodeF *aux = dequeue(&queue);

    assert(aux == p1);
    assert(queue.head == p2);

    free(aux);

    aux = dequeue(&queue);

    assert(aux == p2);
    assert(queue.head == p3);

    free(aux);

    aux = dequeue(&queue);

    assert(aux == p3);
    assert(queue.head == NULL);
    assert(queue.tail == NULL);

    free(aux);

    printf("[OK] Desenfileiramento FIFO\n");

    // Teste 5: desenfileirar fila vazia
    assert(dequeue(&queue) == NULL);

    printf("[OK] Remocao em fila vazia\n");

    // Teste 6: liberar fila
    struct nodeF *p4 = malloc(sizeof(struct nodeF));

    assert(p4 != NULL);

    p4->request.id = 4;
    p4->request.plate = Salada;
    p4->request.turn = 9;

    enqueue(&queue, p4);

    cleanQueue(&queue);

    assert(queue.head == NULL);
    assert(queue.tail == NULL);

    printf("[OK] Liberacao da fila\n");

    printf("\nTodos os testes da fila passaram!\n");

    return 0;
}