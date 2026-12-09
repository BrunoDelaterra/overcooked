#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "lista_simples.h"


char *getIngredient(enum IngredientType type){
    switch(type){
        case Pao:
            return "Pao";
        case Carne:
            return "Carne";
        case Queijo:
            return "Queijo";
        case Alface:
            return "Alface";
        case Tomate:
            return "Tomate";
        case Agua:
            return "Agua";
        default:
            return "Ingrediente desconhecido";
    }
}

void startInventory(struct list1 *estoque){
    estoque->head = NULL;
    estoque->tail = NULL;
}

bool itsVoid (struct list1 *estoque){
    if (estoque->head == NULL)
        return true;
    else
        return false;
}

void addIngredient(struct list1 *estoque,enum IngredientType name, int quantity){

    if(quantity < 0)
        return;

    struct nodeL1 *new = malloc(sizeof(struct nodeL1));

    if(new == NULL)
        return;

    new->ingredient.type = name;
    new->quantity = quantity;
    new->next = NULL;

    if(itsVoid(estoque)){
        estoque->head = new;
        estoque->tail = new;
    }
    else{
        estoque->tail->next = new;
        estoque->tail = new;
    }
}

void incrementIngredient(struct list1 *estoque,enum IngredientType name){
    struct nodeL1 *aux = estoque->head;
    while (aux != NULL){
        if (aux->ingredient.type == name){
            aux->quantity++;
            return;
        }

        aux = aux->next;
    }
}

void decrementIngredient(struct list1 *estoque, enum IngredientType name){
    struct nodeL1 *aux = estoque->head;

    while(aux != NULL){
        if(aux->ingredient.type == name){

            if(aux->quantity > 0)
                aux->quantity--;

            return;
        }

        aux = aux->next;
    }
}

void removeIngredient(struct list1 *estoque,enum IngredientType name){
    struct nodeL1 *aux = estoque->head;
    struct nodeL1 *prev = NULL;

    while(aux != NULL && aux->ingredient.type != name ){
        prev= aux;
        aux = aux->next;
    }

    //nao acha
    if(aux == NULL){
        return;
    }   

    //lista de um elemento
    else if (aux == estoque->head && aux == estoque->tail){
        estoque->head = NULL;
        estoque->tail = NULL;
    }

    //remove do comeco
    else if(aux == estoque->head){
        estoque->head = estoque->head->next;
    }

    //remove do fim
    else if(aux == estoque->tail){
        estoque->tail = prev;
        prev->next = NULL;
    }

    //remove do meio
    else{
        prev->next = aux->next;
    }

    free(aux);
}

struct nodeL1 *findIngredient(struct list1 *estoque,enum IngredientType type){

    struct nodeL1 *aux = estoque->head;

    while(aux != NULL){

        if(aux->ingredient.type == type)
            return aux;

        aux = aux->next;
    }

    return NULL;
}

void cleanInventory(struct list1 *estoque){
    while(estoque->head != NULL){
        removeIngredient(estoque, estoque->head->ingredient.type);
    }
}

