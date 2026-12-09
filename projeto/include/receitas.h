#ifndef RECEITAS_H
#define RECEITAS_H

#include <stdbool.h>
#include "lista_simples.h"

#define NUM_RECIPES 3

// Tipos de receitas
enum RecipeType{
    Hamburguer,
    Salada,
    Sopa
};

// Requisitos de cada ingrediente
struct requirement{
    enum IngredientType type;
    int quantity;
    bool needCut;
    bool needCook;
};

// Estrutura da receita
struct recipe{
    int id;
    enum RecipeType type;
    struct requirement ingredients[6];
    int quantity;
    bool needSoupCook;
};

// Vetor global de receitas
extern struct recipe recipes[NUM_RECIPES];

// Retorna o nome da receita
char *getRecipe(enum RecipeType type);

#endif