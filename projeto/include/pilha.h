#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>
#include "receitas.h"

// No da pilha
struct nodeP{
    struct recipe recipe;
    struct nodeP *next;
};

// Estrutura da pilha
struct stack{
    struct nodeP *top;
};

// Inicializa a pilha
void startStack(struct stack *pilha);

// Verifica se a pilha esta vazia
bool itsVoidP(struct stack *pilha);

// Insere um prato na pilha
void push(struct stack *pilha, struct nodeP *recipe);

// Remove e retorna o prato do topo
struct nodeP *pop(struct stack *pilha);

// Consulta o prato do topo
struct nodeP *peek(struct stack *pilha);

// Libera toda a memoria da pilha
void cleanStack(struct stack *pilha);

#endif