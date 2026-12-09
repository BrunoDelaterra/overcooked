#ifndef JOGO_H
#define JOGO_H

#include <stdbool.h>
#include "receitas.h"
#include "lista_simples.h"
#include "lista_dupla.h"
#include "fila.h"
#include "pilha.h"

// Constantes do jogo
#define MAX_ORDERS 5
#define ORDER_INTERVAL 3
#define ORDER_DEADLINE 25
#define DELIVERY_POINTS 100
#define BONUS_POINTS 10
#define DISCARD_PENALTY 20
#define EXPIRED_PENALTY 50
#define INITIAL_LIVES 3
#define WIN_POINTS 500

// Estado geral do jogo
struct header{
    int turn;
    int points;
    int lifes;
};

// Estado da preparacao ativa
struct preparation{
    bool active;
    struct recipe recipe;
    bool cutDone[6];
    bool cookDone[6];
    bool soupCooked;
};

// Inicializacao
void startStock(struct list1 *stock);

void startHeader(struct header *header);

void initPreparation(struct preparation *prep);

// Verificacoes
bool verifyStation(struct nodeL2 *station, enum StationType place);

bool verifyPreparation(struct preparation *prep);

// Pontuacao
void addPoints(struct header *header, struct request *request);

void removePoints(struct header *header, int op);

// Gerenciamento de pedidos
enum RecipeType randomRecipe(void);

int countOrders(struct queue *queue);

void generateOrder(struct queue *queue, struct header *header);

void checkExpiredOrder(struct header *header, struct queue *queue);

// Gerenciamento de turnos
void nextTurn(struct header *header, struct queue *queue);

// Gerenciamento de ingredientes
bool checkIngredients(struct list1 *estoque,struct recipe *recipe);

bool consumeIngredients(struct list1 *stock,struct recipe *recipe,struct nodeL2 *station);

// Preparacao das receitas
bool startPreparation(struct preparation *prep,struct recipe *recipe, struct list1 *stock,struct header *header, struct queue *queue,struct nodeL2 *station);

bool cutIngredient(struct preparation *prep, enum IngredientType type,
    struct header *header, struct queue *queue,
    struct nodeL2 *station);

bool cookIngredient(struct preparation *prep, enum IngredientType type,
    struct header *header, struct queue *queue,
    struct nodeL2 *station);

bool cookSoap(struct preparation *prep, struct header *header,
    struct queue *queue, struct nodeL2 *station);

bool assembleRecipe(struct preparation *prep, struct stack *stack,
    struct header *header, struct queue *queue,
    struct nodeL2 *station);

// Entrega e descarte
bool deliveryOrder(struct stack *stack, struct header *header,
    struct queue *queue, struct nodeL2 *station);

bool discardPlate(struct stack *stack, struct header *header,
    struct queue *queue, struct nodeL2 *station);

// Movimentacao entre estacoes
struct nodeL2 *movInKitchen(struct nodeL2 *station, char mov,
    struct header *header, struct queue *queue);

// Encerramento do jogo
bool gameOver(struct header *header);

#endif