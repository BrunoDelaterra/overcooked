#include "pilha.h"
#include <stdio.h>
#include <stdlib.h>



void startStack(struct stack *pilha){
    pilha->top = NULL;
}

bool itsVoidP(struct stack *pilha){
    if(pilha->top == NULL)
        return true;

    return false;
}

void push(struct stack *pilha, struct nodeP *recipe){
    recipe->next = pilha->top;
    pilha->top = recipe;
}

struct nodeP *pop(struct stack *pilha){ 
    struct nodeP *aux = pilha->top;
    //confere se a pilha é vazia
    if(aux == NULL)
        return NULL;
    
    pilha->top = aux->next;
    aux->next = NULL;

    return aux; // nao da o free pq ele vai lista dos entregues
}

struct nodeP *peek(struct stack *pilha){
    return pilha->top;
}

void cleanStack(struct stack *pilha){
    struct nodeP *aux = pilha->top;
    while(pilha->top != NULL){
        pilha->top = aux->next;
        free(aux);
        aux = pilha->top;
    }
}