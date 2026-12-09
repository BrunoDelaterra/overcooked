#include "jogo.h"
#include <stdio.h>
#include <stdlib.h>
#define MAX_ORDERS 5
#define ORDER_INTERVAL 3
#define ORDER_DEADLINE 25
#define DELIVERY_POINTS 100
#define BONUS_POINTS 10
#define DISCARD_PENALTY 20
#define EXPIRED_PENALTY 50
#define INITIAL_LIVES 3
#define WIN_POINTS 500


void startStock(struct list1 *stock){
    startInventory(stock);

    addIngredient(stock, Pao, 10);
    addIngredient(stock, Carne, 10);
    addIngredient(stock, Queijo, 10);
    addIngredient(stock, Alface, 10);
    addIngredient(stock, Tomate, 10);
    addIngredient(stock, Agua, 10);
}

bool verifyStation(struct nodeL2 *station, enum StationType place){
    // Verifica se esta na estacao correta
    if(station == NULL || station->station.type != place)
        return false;
    
    return true;
}

bool verifyPreparation(struct preparation *prep) {
    // Verifica se existe uma preparacao ativa
    if(!prep->active)
        return false;
    
    return true;
}

void startHeader(struct header *header){
    header->points = 0;
    header->lifes = INITIAL_LIVES;
    header->turn = 0;
}

void addPoints(struct header *header, struct request *request){
    int remaining = turnToComplete(header->turn, request->turn);

    if(remaining < 0)
        return;

    header->points += DELIVERY_POINTS + BONUS_POINTS * remaining;
}

void removePoints(struct header *header, int op){
    if (op == 0)
        header->points -= EXPIRED_PENALTY;
    else    
        header->points -= DISCARD_PENALTY;

    if(header->points < 0)
        header->points = 0;
        
}

enum RecipeType randomRecipe(){
    return rand() % 3;
}

int countOrders(struct queue *queue){
    int count = 0;
    struct nodeF *aux = queue->head;

    while(aux != NULL){
        count++;
        aux = aux->next;
    }

    return count;
}

void generateOrder(struct queue *queue, struct header *header){
    static int id = 0;

    if (header->turn % ORDER_INTERVAL == 0 && countOrders(queue) < MAX_ORDERS){ 

        struct nodeF *new = malloc(sizeof(struct nodeF));
        if(new == NULL)
            return;

        new->request.id = id++;
        new->request.plate = randomRecipe();
        new->request.turn = header->turn;
        new->next = NULL;

        enqueue(queue, new);
    }
}

void checkExpiredOrder(struct header *header,struct queue *queue){
    while(queue->head != NULL && header->lifes > 0){
        int remaining = turnToComplete(header->turn, queue->head->request.turn);
        if(remaining < 0){
            struct nodeF *aux = dequeue(queue);
            removePoints(header,0);
            header->lifes--;
            free(aux);
        }
        else
            return;
    }
}

void nextTurn(struct header *header, struct queue *queue){
    header->turn++;
    checkExpiredOrder(header, queue);

    if(header->lifes > 0 && header->points < WIN_POINTS)
        generateOrder(queue, header);
    
}

bool checkIngredients(struct list1 *estoque,struct recipe *recipe){

    for(int i = 0; i < recipe->quantity; i++){

        struct nodeL1 *aux = findIngredient(estoque,recipe->ingredients[i].type);

        if(aux == NULL)
            return false;

        if(aux->quantity < recipe->ingredients[i].quantity)
            return false;
    }

    return true;
}

bool consumeIngredients(struct list1 *stock, struct recipe *recipe,struct nodeL2 *station){
    
    if(!verifyStation(station,Estoque))
        return false;

    // Verifica se todos os ingredientes estao disponiveis
    if(!checkIngredients(stock, recipe))
        return false;

    for(int i = 0; i < recipe->quantity; i++){

        struct nodeL1 *aux = stock->head;

        // Busca o ingrediente no estoque
        while(aux != NULL && aux->ingredient.type != recipe->ingredients[i].type)
            aux = aux->next;

        // Desconta a quantidade necessaria
        if(aux != NULL)
            aux->quantity -= recipe->ingredients[i].quantity;
    }

    return true;
}

void initPreparation(struct preparation *prep){
    prep->active = false;
    prep->soupCooked = false;

    for(int i = 0; i < 6; i++){
        prep->cutDone[i] = false;
        prep->cookDone[i] = false;
    }
}

bool startPreparation(struct preparation *prep,struct recipe *recipe, struct list1 *stock,
    struct header *header,struct queue *queue,struct nodeL2 *station){

    if(verifyPreparation(prep))
        return false;

    // Verifica a disponibilidade dos ingredientes
    if(!checkIngredients(stock, recipe))
        return false;

    // Verifica a estacao e consome os ingredientes
    if(!consumeIngredients(stock, recipe, station))
        return false;

    // Define a receita em preparacao
    prep->recipe = *recipe;
    prep->active = true;
    prep->soupCooked = false;

    // Define todas as operacoes como pendentes
    for(int i = 0; i < 6; i++){
        prep->cutDone[i] = false;
        prep->cookDone[i] = false;
    }

    nextTurn(header, queue);

    return true;
}

bool cutIngredient(struct preparation *prep,enum IngredientType type,
    struct header *header,struct queue *queue,struct nodeL2 *station){

    if(!verifyPreparation(prep))
        return false;

    //verifica estacao
    if(!verifyStation(station,Corte))
        return false;

    // Percorre os ingredientes da receita
    for(int i = 0; i < prep->recipe.quantity; i++){

        if(prep->recipe.ingredients[i].type == type){

            // Verifica se o ingrediente precisa de corte
            if(!prep->recipe.ingredients[i].needCut)
                return false;

            // Verifica se ja foi cortado
            if(prep->cutDone[type])
                return false;

            // Registra o corte
            prep->cutDone[type] = true;

            nextTurn(header, queue);

            return true;
        }
    }

    // Ingrediente nao pertence a receita
    return false;
}

bool cookIngredient(struct preparation *prep,enum IngredientType type,
    struct header *header,struct queue *queue, struct nodeL2 *station){

    if(!verifyPreparation(prep))
        return false;

    if(!verifyStation(station, Fogão))
        return false;

    // Percorre os ingredientes da receita
    for(int i = 0; i < prep->recipe.quantity; i++){

        if(prep->recipe.ingredients[i].type == type){

            // Verifica se o ingrediente precisa de corte
            if(!prep->recipe.ingredients[i].needCook)
                return false;

            // Verifica se ja foi cortado
            if(prep->cookDone[type])
                return false;

            if(prep->recipe.ingredients[i].needCut && !prep->cutDone[type])
                 return false;

            // Registra o corte
            prep->cookDone[type] = true;

            nextTurn(header, queue);

            return true;
        }
    }

    // Ingrediente nao pertence a receita
    return false;
}

bool cookSoap(struct preparation *prep,struct header *header,
    struct queue *queue, struct nodeL2 *station){

    if(!verifyPreparation(prep))
        return false;

    if(!verifyStation(station, Fogão))
        return false;

    if(!prep->recipe.needSoupCook)
        return false;

    if(prep->soupCooked)
        return false;

    //confere se todos os cortes foram feitos
    for(int i = 0; i < prep->recipe.quantity; i++){

        enum IngredientType type = prep->recipe.ingredients[i].type;

        if(prep->recipe.ingredients[i].needCut && !prep->cutDone[type])
            return false;
    }
    
    prep->soupCooked = true;

    nextTurn(header, queue);

    return true;
    
}

bool assembleRecipe(struct preparation *prep,struct stack *stack,
    struct header *header,struct queue *queue, struct nodeL2 *station){

    
    if(!verifyPreparation(prep))
        return false;

    if(!verifyStation(station, Montagem))
        return false;

    for(int i=0; i < prep->recipe.quantity;i++){
        
        enum IngredientType type = prep->recipe.ingredients[i].type;

        //confere se todos os cortes foram feitos
        if(prep->recipe.ingredients[i].needCut && !prep->cutDone[type])
            return false;
        
        //confere se todos os cozimentos foram feitos
        if(prep->recipe.ingredients[i].needCook && !prep->cookDone[type])
            return false;
    }

    //confere a sopa
    if(prep->recipe.needSoupCook && !prep->soupCooked)
        return false;
    
    struct nodeP *aux = malloc(sizeof(struct nodeP));
    
    if(aux == NULL)
        return false;

    //inserindo na pilha
    aux->recipe = prep->recipe;
    push(stack,aux);

    prep->active = false;

    nextTurn(header,queue);

    return true;
    
}

bool deliveryOrder(struct stack *stack,
    struct header *header, struct queue *queue,
    struct nodeL2 *station){

    // Verifica se esta na estacao correta
    if(!verifyStation(station, Entrega))
        return false;

    // Verifica se a pilha esta vazia
    if(stack->top == NULL)
        return false;

    // Verifica se a fila esta vazia
    if(queue->head == NULL)
        return false;

    // Verifica se o prato corresponde ao pedido
    if(stack->top->recipe.type != queue->head->request.plate)
        return false;

    // Adiciona os pontos pela entrega
    addPoints(header, &queue->head->request);

    // Remove o prato da pilha
    struct nodeP *plate = pop(stack);

    // Remove o pedido da fila
    struct nodeF *order = dequeue(queue);

    // Libera a memoria
    free(plate);
    free(order);

    nextTurn(header, queue);

    return true;
}

bool discardPlate(struct stack *stack, struct header *header,
    struct queue *queue, struct nodeL2 *station){

    // Verifica se esta na estacao correta
    if(!verifyStation(station, Entrega))
        return false;

    // Verifica se a pilha esta vazia
    if(stack->top == NULL)
        return false;

    // Remove o prato do topo
    struct nodeP *aux = pop(stack);

    // Libera a memoria do prato
    free(aux);

    // Desconta 20 pontos
    removePoints(header, 1);

    // Consome um turno
    nextTurn(header, queue);

    return true;
}

struct nodeL2 *movInKitchen(struct nodeL2 *station, char mov,
    struct header *header, struct queue *queue){

    if(station == NULL)
        return NULL;

    if(mov == 'w'  && station->next != NULL){

        station = station->next;
        nextTurn(header, queue);
    }
    else if(mov == 's' && station->previous != NULL){

        station = station->previous;
        nextTurn(header, queue);
    }

    return station;
}

bool gameOver(struct header *header){
    return header->lifes <= 0 || header->points >= WIN_POINTS;
}


