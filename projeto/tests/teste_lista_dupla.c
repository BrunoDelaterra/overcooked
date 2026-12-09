#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lista_dupla.h"

int main(void){

    struct list kitchen;

    bool success = makeKitchen(&kitchen);
    assert(success);

    // Teste 1: inicializacao
    assert(kitchen.head != NULL);
    assert(kitchen.tail != NULL);

    assert(kitchen.head->station.type == Estoque);
    assert(kitchen.tail->station.type == Entrega);

    assert(kitchen.head->previous == NULL);
    assert(kitchen.tail->next == NULL);

    printf("[OK] Inicializacao da cozinha\n");

    // Teste 2: percorrer para frente
    struct nodeL2 *aux = kitchen.head;
    int count = 0;

    while(aux != NULL){
        assert(aux->station.id == count);

        if(aux->next != NULL)
            assert(aux->next->previous == aux);

        count++;
        aux = aux->next;
    }

    assert(count == 5);

    printf("[OK] Percurso para frente\n");

    // Teste 3: percorrer para tras
    aux = kitchen.tail;
    count = 4;

    while(aux != NULL){
        assert(aux->station.id == count);

        if(aux->previous != NULL)
            assert(aux->previous->next == aux);

        count--;
        aux = aux->previous;
    }

    assert(count == -1);

    printf("[OK] Percurso para tras\n");

    // Teste de busca por identificador
    assert(findStation(&kitchen, 0) == kitchen.head);
    assert(findStation(&kitchen, 4) == kitchen.tail);
    assert(findStation(&kitchen, 2)->station.type == Fogão);
    assert(findStation(&kitchen, 99) == NULL);

    printf("[OK] Busca por identificador\n");

    // Teste 4: remover estacao intermediaria
    struct nodeL2 *corte = kitchen.head->next;
    struct nodeL2 *fogao = corte->next;
    struct nodeL2 *montagem = fogao->next;

    removeStation(&kitchen, fogao);

    assert(corte->next == montagem);
    assert(montagem->previous == corte);

    printf("[OK] Remocao e atualizacao dos vizinhos\n");

    // Teste 5: inserir no meio
    struct nodeL2 *new = malloc(sizeof(struct nodeL2));

    assert(new != NULL);

    new->station.id = 2;
    new->station.type = Fogão;
    new->next = NULL;
    new->previous = NULL;

    addStation(&kitchen, new);

    assert(corte->next == new);
    assert(new->previous == corte);
    assert(new->next == montagem);
    assert(montagem->previous == new);

    printf("[OK] Insercao no meio\n");

    // Teste 6: remover primeira estacao
    removeStation(&kitchen, kitchen.head);

    assert(kitchen.head->station.type == Corte);
    assert(kitchen.head->previous == NULL);

    printf("[OK] Remocao do primeiro\n");

    // Teste 7: remover ultima estacao
    removeStation(&kitchen, kitchen.tail);

    assert(kitchen.tail->station.type == Montagem);
    assert(kitchen.tail->next == NULL);

    printf("[OK] Remocao do ultimo\n");

    // Teste 8: inserir no inicio
    new = malloc(sizeof(struct nodeL2));
    assert(new != NULL);

    new->station.id = 0;
    new->station.type = Estoque;

    addStation(&kitchen, new);

    assert(kitchen.head == new);
    assert(new->previous == NULL);
    assert(new->next->previous == new);

    printf("[OK] Insercao no inicio\n");

    // Teste 9: inserir no fim
    new = malloc(sizeof(struct nodeL2));
    assert(new != NULL);

    new->station.id = 4;
    new->station.type = Entrega;

    addStation(&kitchen, new);

    assert(kitchen.tail == new);
    assert(new->next == NULL);
    assert(new->previous->next == new);

    printf("[OK] Insercao no fim\n");

    // Teste 10: liberar memoria
    cleanKitchen(&kitchen);

    assert(kitchen.head == NULL);
    assert(kitchen.tail == NULL);

    printf("[OK] Liberacao da cozinha\n");

    printf("\nTodos os testes da lista dupla passaram!\n");

    return 0;

    // Teste de operacoes com lista vazia
    assert(findStation(&kitchen, 0) == NULL);

    cleanKitchen(&kitchen);

    assert(kitchen.head == NULL);
    assert(kitchen.tail == NULL);

    printf("[OK] Operacoes com lista vazia\n");
}