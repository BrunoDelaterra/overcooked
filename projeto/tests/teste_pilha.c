#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "pilha.h"
#include "receitas.h"

int main(void){

    struct stack stack;
    startStack(&stack);

    // Teste 1: pilha vazia
    assert(stack.top == NULL);
    assert(itsVoidP(&stack));
    assert(peek(&stack) == NULL);

    struct nodeP *empty = pop(&stack);
    assert(empty == NULL);

    printf("[OK] Pilha vazia\n");

    // Cria tres pratos
    struct nodeP *p1 = malloc(sizeof(struct nodeP));
    struct nodeP *p2 = malloc(sizeof(struct nodeP));
    struct nodeP *p3 = malloc(sizeof(struct nodeP));

    assert(p1 != NULL);
    assert(p2 != NULL);
    assert(p3 != NULL);

    p1->recipe = recipes[0];
    p2->recipe = recipes[1];
    p3->recipe = recipes[2];

    // Teste 2: empilhar
    push(&stack, p1);
    assert(stack.top == p1);
    assert(p1->next == NULL);
    assert(!itsVoidP(&stack));

    push(&stack, p2);
    assert(stack.top == p2);
    assert(p2->next == p1);

    push(&stack, p3);
    assert(stack.top == p3);
    assert(p3->next == p2);
    assert(!itsVoidP(&stack));

    printf("[OK] Empilhamento\n");

    // Teste 3: consultar topo sem remover
    assert(peek(&stack) == p3);
    assert(stack.top == p3);
    assert(p3->next == p2);

    printf("[OK] Consulta do topo\n");

    // Teste 4: desempilhar respeitando LIFO
    struct nodeP *aux = pop(&stack);
    assert(aux == p3);
    assert(aux->next == NULL);
    assert(stack.top == p2);
    free(aux);

    aux = pop(&stack);
    assert(aux == p2);
    assert(aux->next == NULL);
    assert(stack.top == p1);
    free(aux);

    aux = pop(&stack);
    assert(aux == p1);
    assert(aux->next == NULL);
    assert(stack.top == NULL);
    free(aux);

    assert(itsVoidP(&stack));
    printf("[OK] Desempilhamento LIFO\n");

    // Teste 5: desempilhar pilha vazia
    empty = pop(&stack);
    assert(empty == NULL);
    assert(peek(&stack) == NULL);
    assert(itsVoidP(&stack));

    printf("[OK] Remocao em pilha vazia\n");

    // Teste 6: liberar pilha com varios elementos
    struct nodeP *p4 = malloc(sizeof(struct nodeP));
    struct nodeP *p5 = malloc(sizeof(struct nodeP));

    assert(p4 != NULL);
    assert(p5 != NULL);

    p4->recipe = recipes[0];
    p5->recipe = recipes[1];

    push(&stack, p4);
    push(&stack, p5);

    cleanStack(&stack);

    assert(stack.top == NULL);
    assert(itsVoidP(&stack));
    assert(peek(&stack) == NULL);

    printf("[OK] Liberacao da pilha\n");

    // Teste 7: liberar pilha ja vazia
    cleanStack(&stack);
    assert(stack.top == NULL);
    assert(itsVoidP(&stack));

    printf("[OK] Liberacao de pilha vazia\n");
    printf("\nTodos os testes da pilha passaram!\n");

    return 0;
}