#ifndef LISTA_SIMPLES_H
#define LISTA_SIMPLES_H

#include <stdbool.h>

// Tipos de ingredientes
enum IngredientType{
    Pao,
    Carne,
    Queijo,
    Alface,
    Tomate,
    Agua
};

// Dados do ingrediente
struct ingredient{
    enum IngredientType type;
};

// No da lista simplesmente encadeada
struct nodeL1{
    struct ingredient ingredient;
    int quantity;
    struct nodeL1 *next;
};

// Estrutura do estoque
struct list1{
    struct nodeL1 *head;
    struct nodeL1 *tail;
};

// Retorna o nome do ingrediente
char *getIngredient(enum IngredientType type);

// Inicializa o estoque
void startInventory(struct list1 *estoque);

// Verifica se o estoque esta vazio
bool itsVoid(struct list1 *estoque);

// Adiciona um ingrediente
void addIngredient(struct list1 *estoque, enum IngredientType name, int quantity);

// Incrementa a quantidade
void incrementIngredient(struct list1 *estoque, enum IngredientType name);

// Decrementa a quantidade
void decrementIngredient(struct list1 *estoque, enum IngredientType name);

// Remove um ingrediente
void removeIngredient(struct list1 *estoque, enum IngredientType name);

//procura no estoque
struct nodeL1 *findIngredient(struct list1 *estoque,enum IngredientType type);

//limpa o estoque
void cleanInventory(struct list1 *estoque);

#endif