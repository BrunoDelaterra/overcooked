#include "lista_dupla.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


char *getStation(enum StationType type){
    switch(type){
        case Estoque:
            return "Estoque";
        case Corte:
            return "Corte";
        case Fogão:
            return "Fogao";
        case Montagem:
            return "Montagem";
        case Entrega:
            return "Entrega";
        default:
            return "Estacao desconhecida";
    }
}

void addStation(struct list *kitchen, struct nodeL2 *station){
    struct nodeL2 *aux = kitchen->head;

    //ordenacao pelo id
    while(aux !=NULL && aux->station.id < station->station.id){
        aux = aux->next;
    }

    //lista vazia
    if(kitchen->head == NULL){
        station->next = NULL;
        station->previous = NULL;
        kitchen->head = station;
        kitchen->tail = station;
    }

    //insercao no comeco
    else if(aux == kitchen->head){
        station->next = kitchen->head;
        station->previous = NULL;
        kitchen->head->previous = station;
        kitchen->head = station;
    }

    //insercao no fim
    else if(aux == NULL){
        station->next = NULL;
        station->previous = kitchen->tail;
        kitchen->tail->next = station;
        kitchen->tail = station;
    }

    //insercao no meio
    else{
        station->next = aux;
        station->previous = aux->previous;
        aux->previous->next = station;
        aux->previous = station;
    }
}

void removeStation(struct list *kitchen, struct nodeL2 *station){
    struct nodeL2 *aux = kitchen->head;
    
    while(aux != NULL && aux->station.id != station->station.id){
        aux = aux->next;
    }

    //elemento nao econtrado
    if (aux == NULL){
        return;
    }
    //unico elemento na lista
    if(aux == kitchen->head && aux == kitchen->tail){
        kitchen->head = NULL;
        kitchen->tail = NULL;
    }

    //primeiro elemento
    else if(aux == kitchen->head){
        kitchen->head->next->previous = NULL;
        kitchen->head = kitchen->head->next;
    }

    //remove do fim
    else if(aux == kitchen->tail){
        kitchen->tail->previous->next = NULL;
        kitchen->tail = kitchen->tail->previous;
    }

    //remove do meio
    else{
        aux->previous->next = aux->next;
        aux->next->previous = aux->previous;
    }
    free(aux);
}

bool makeKitchen(struct list *kitchen){

    kitchen->head = NULL;
    kitchen->tail = NULL;

    for(int i = 0; i < 5; i++){

        struct nodeL2 *new = malloc(sizeof(struct nodeL2));

        if(new == NULL){

            // Libera as estacoes ja criadas
            cleanKitchen(kitchen);

            return false;
        }

        new->station.id = i;
        new->station.type = (enum StationType)i;

        new->next = NULL;
        new->previous = NULL;

        addStation(kitchen, new);
    }

    return true;
}

struct nodeL2 *findStation(struct list *kitchen, int id){

    struct nodeL2 *aux = kitchen->head;

    while(aux != NULL){

        if(aux->station.id == id)
            return aux;

        aux = aux->next;
    }

    return NULL;
}

void cleanKitchen(struct list *kitchen){
    while(kitchen->head != NULL){
        removeStation(kitchen, kitchen->head);
    }
}


