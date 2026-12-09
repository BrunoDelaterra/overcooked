#ifndef INTERFACE_H
#define INTERFACE_H

#include "jogo.h"
#include "receitas.h"
#include "lista_simples.h"
#include "pilha.h"
#include "fila.h"

// Exibe o cabecalho do jogo
void printHeader(struct header *header);

// Exibe os pratos da bancada
void printStack(struct stack *stack);

// Exibe os ingredientes do estoque
void printInventory(struct list1 *estoque);

// Exibe o menu do estoque
void printInventoryMenu(void);

// Exibe os pedidos pendentes
void printOrder(struct queue *queue, struct header *header);

// Exibe o menu principal
void printMenu(void);

// Exibe a interface completa do jogo
void printPreparation(struct preparation *prep);

void printGameInterface(struct header *header,struct queue *queue);

void peekIngredients(struct preparation *prep);

void clearScreen();

void waitEnter();

void printPreparation(struct preparation *prep);

void inventoryInterface(struct list1 *stock, struct preparation *prep,
    struct header *header, struct queue *queue, struct nodeL2 *currentStation);

void refreshScreen(struct preparation *prep);

#endif