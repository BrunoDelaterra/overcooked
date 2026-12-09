#include <stdio.h>
#include <assert.h>
#include "lista_simples.h"

int main(void){

    struct list1 estoque;
    startInventory(&estoque);

    // Teste 1: lista vazia
    assert(estoque.head == NULL);
    assert(estoque.tail == NULL);
    assert(itsVoid(&estoque));

    printf("[OK] Lista vazia\n");

    // Teste 2: inserir ingredientes
    addIngredient(&estoque, Pao, 10);
    addIngredient(&estoque, Carne, 5);
    addIngredient(&estoque, Queijo, 3);

    assert(estoque.head != NULL);
    assert(estoque.tail != NULL);
    assert(estoque.head->ingredient.type == Pao);
    assert(estoque.tail->ingredient.type == Queijo);
    assert(estoque.tail->next == NULL);
    assert(!itsVoid(&estoque));

    printf("[OK] Insercao de ingredientes\n");

    // Teste 3: buscar ingrediente
    struct nodeL1 *aux = findIngredient(&estoque, Carne);

    assert(aux != NULL);
    assert(aux->ingredient.type == Carne);
    assert(aux->quantity == 5);

    printf("[OK] Busca de ingrediente\n");

    // Teste 4: buscar ingrediente inexistente
    assert(findIngredient(&estoque, Agua) == NULL);

    printf("[OK] Busca de ingrediente inexistente\n");

    // Teste 5: incrementar ingrediente
    incrementIngredient(&estoque, Carne);

    aux = findIngredient(&estoque, Carne);

    assert(aux->quantity == 6);

    printf("[OK] Incremento de ingrediente\n");

    // Teste 6: decrementar ingrediente
    decrementIngredient(&estoque, Carne);

    assert(aux->quantity == 5);

    printf("[OK] Decremento de ingrediente\n");

    // Teste 7: impedir quantidade abaixo de zero
    addIngredient(&estoque, Agua, 1);

    decrementIngredient(&estoque, Agua);
    decrementIngredient(&estoque, Agua);

    aux = findIngredient(&estoque, Agua);

    assert(aux != NULL);
    assert(aux->quantity == 0);

    removeIngredient(&estoque, Agua);

    printf("[OK] Decremento abaixo de zero bloqueado\n");

    // Teste 8: impedir insercao de quantidade negativa
    addIngredient(&estoque, Alface, -5);

    assert(findIngredient(&estoque, Alface) == NULL);

    printf("[OK] Insercao de quantidade negativa bloqueada\n");

    // Teste 9: remover ingrediente do meio
    removeIngredient(&estoque, Carne);

    assert(findIngredient(&estoque, Carne) == NULL);
    assert(estoque.head->next == estoque.tail);
    assert(estoque.tail->ingredient.type == Queijo);

    printf("[OK] Remocao do meio\n");

    // Teste 10: remover primeiro ingrediente
    removeIngredient(&estoque, Pao);

    assert(findIngredient(&estoque, Pao) == NULL);
    assert(estoque.head->ingredient.type == Queijo);
    assert(estoque.head == estoque.tail);

    printf("[OK] Remocao do primeiro\n");

    // Teste 11: inserir e remover o ultimo
    addIngredient(&estoque, Tomate, 4);
    removeIngredient(&estoque, Tomate);

    assert(findIngredient(&estoque, Tomate) == NULL);
    assert(estoque.tail->ingredient.type == Queijo);
    assert(estoque.tail->next == NULL);

    printf("[OK] Remocao do ultimo\n");

    // Teste 12: remover ingrediente inexistente
    removeIngredient(&estoque, Carne);

    assert(estoque.head == estoque.tail);
    assert(estoque.head->ingredient.type == Queijo);

    printf("[OK] Remocao de ingrediente inexistente\n");

    // Teste 13: remover unico elemento
    removeIngredient(&estoque, Queijo);

    assert(estoque.head == NULL);
    assert(estoque.tail == NULL);

    printf("[OK] Remocao do unico elemento\n");

    // Teste 14: operar com lista vazia
    removeIngredient(&estoque, Pao);
    incrementIngredient(&estoque, Pao);
    decrementIngredient(&estoque, Pao);

    assert(findIngredient(&estoque, Pao) == NULL);
    assert(estoque.head == NULL);
    assert(estoque.tail == NULL);
    assert(itsVoid(&estoque));

    printf("[OK] Operacoes em lista vazia\n");

    // Teste 15: liberar estoque
    addIngredient(&estoque, Agua, 10);
    addIngredient(&estoque, Tomate, 10);

    cleanInventory(&estoque);

    assert(estoque.head == NULL);
    assert(estoque.tail == NULL);
    assert(itsVoid(&estoque));

    printf("[OK] Liberacao do estoque\n");

    printf("\nTodos os testes da lista simples passaram!\n");

    return 0;
}