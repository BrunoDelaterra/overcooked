#include "receitas.h"
#include <stdio.h>

struct recipe recipes[NUM_RECIPES] = {
    {
        .id = 0,
        .type = Hamburguer,
        .quantity = 3,
        .ingredients = {
            {Pao, 1, true, false},
            {Carne, 1, false, true},
            {Queijo, 1, false, false}
        },
        .needSoupCook = false
    },
    {
        .id = 1,
        .type = Salada,
        .quantity = 2,
        .ingredients = {
            {Alface, 1, true, false},
            {Tomate, 1, true, false}
        },
        .needSoupCook = false
    },
    {
        .id = 2,
        .type = Sopa,
        .quantity = 2,
        .ingredients = {
            {Tomate, 1, true, false},
            {Agua, 1, false, false}
        },
        .needSoupCook = true
    }
};

char *getRecipe(enum RecipeType type){
    switch(type){
        case Hamburguer:
            return "Hamburguer";
        case Salada:
            return "Salada";
        case Sopa:
            return "Sopa";
        default:
            return "Receita desconhecida";
    }
}

