#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "jogo.h"
#include "interface.h"
#include "receitas.h"
#include "lista_simples.h"
#include "lista_dupla.h"
#include "pilha.h"
#include "fila.h"

#define TEST_MODE 1 

int main(void){

    // Estruturas do jogo
    struct header header;
    struct list1 stock;
    struct list kitchen;
    struct stack stack;
    struct queue queue;
    struct preparation prep;

    struct nodeL2 *currentStation;

    char option;
    int selectedRecipe;
    int ingredient;

    bool running = true;

    // Inicializacao da aleatoriedade
    if(TEST_MODE)
        srand(42);
    else
        srand(time(NULL));

    if(!makeKitchen(&kitchen)){
        printf("Erro ao inicializar a cozinha!\n");
        return EXIT_FAILURE;
    }

    // Inicializacao das estruturas
    startHeader(&header);
    startStock(&stock);
    startStack(&stack);
    startQueue(&queue);
    initPreparation(&prep);

    // Jogador comeca no estoque
    currentStation = kitchen.head;

    generateOrder(&queue, &header);
    // Loop principal
    while(running && !gameOver(&header)){

        clearScreen();

        printGameInterface(&header, &queue);

        printStack(&stack);

        printPreparation(&prep);

        printf("\nEstacao atual: %s\n",
            getStation(currentStation->station.type));

        printf("Opcao: ");
        
        if(scanf(" %c", &option) != 1)
            break;

        switch(option){

            // Consultar pedidos
            case '1':
                clearScreen();
                printOrder(&queue, &header);
                waitEnter();
                break;

            // Consultar estoque
            case '2':
                inventoryInterface(&stock, &prep, &header,
                                    &queue, currentStation);
                break;

            // Avancar estacao
            case 'w':
            case 'W':
                currentStation = movInKitchen(
                    currentStation, 'w', &header, &queue);
                break;

            // Voltar estacao
            case 's':
            case 'S':
                currentStation = movInKitchen(
                    currentStation, 's', &header, &queue);
                break;

            // Entregar prato
            case '3':
                if(!deliveryOrder(&stack, &header,
                                  &queue, currentStation))
                    printf("Nao foi possivel entregar o prato!\n");
                break;

            // Iniciar preparacao
            case '4':

                // Verifica se o jogador esta no estoque
                if(!verifyStation(currentStation, Estoque)){
                    printf("Voce precisa estar na estacao Estoque!\n");
                    waitEnter();
                    break;
                }

                printf("\nReceitas disponiveis:\n");

                for(int i = 0; i < NUM_RECIPES; i++){
                    printf("[%d] %s\n",i, getRecipe(recipes[i].type));
                }

                printf("Selecione uma receita: ");

                if(scanf("%d", &selectedRecipe) != 1){
                    printf("Entrada invalida!\n");

                    int c;
                    while((c = getchar()) != '\n' && c != EOF);

                    break;
                }

                if(selectedRecipe < 0 || selectedRecipe >= NUM_RECIPES){
                    printf("Receita invalida!\n");
                    break;
                }

                if(!startPreparation(&prep,
                                     &recipes[selectedRecipe],
                                     &stock, &header,
                                     &queue, currentStation))
                    printf("Nao foi possivel iniciar o preparo!\n");

                break;

            // Cortar ingrediente
            case '5':

                 if(!verifyStation(currentStation, Corte)){
                    printf("Voce precisa estar na estacao Corte!\n");
                    waitEnter();
                    break;
                }
                
                peekIngredients(&prep);

                printf("Selecione o ingrediente:\n");

                for(int i = 0; i < 6; i++)
                    printf("[%d] %s\n", i, getIngredient(i));

                if(scanf("%d", &ingredient) != 1){

                    int c;
                    while((c = getchar()) != '\n' && c != EOF);

                    printf("Entrada invalida!\n");
                    break;
                }

                if(ingredient < 0 || ingredient >= 6){
                    printf("Ingrediente invalido!\n");
                    break;
                }

                if(!cutIngredient(&prep, ingredient,
                                  &header, &queue,
                                  currentStation))
                    printf("Nao foi possivel cortar!\n");

                break;

            // Cozinhar ingrediente
            case '6':

                 // Verifica se o jogador esta no fogao
                if(!verifyStation(currentStation, Fogão)){
                    printf("Voce precisa estar na estacao Fogao!\n");
                    waitEnter();
                    break;
                }   

                peekIngredients(&prep);

                printf("Selecione o ingrediente:\n");

                for(int i = 0; i < 6; i++)
                    printf("[%d] %s\n", i, getIngredient(i));

                if(scanf("%d", &ingredient) != 1){

                    int c;
                    while((c = getchar()) != '\n' && c != EOF);

                    printf("Entrada invalida!\n");
                    break;
                }

                if(ingredient < 0 || ingredient >= 6){
                    printf("Ingrediente invalido!\n");
                    break;
                }

                if(!cookIngredient(&prep, ingredient,
                                   &header, &queue,
                                   currentStation))
                    printf("Nao foi possivel cozinhar!\n");

                break;

            // Cozinhar sopa
            case '7':
                if(!cookSoap(&prep, &header,
                             &queue, currentStation))
                    printf("Nao foi possivel cozinhar a sopa!\n");
                break;

            // Montar prato
            case '8':
                if(!assembleRecipe(&prep, &stack,
                                   &header, &queue,
                                   currentStation))
                    printf("Nao foi possivel montar o prato!\n");
                break;

            // Descartar prato
            case '9':
                if(!discardPlate(&stack, &header,
                                 &queue, currentStation))
                    printf("Nao foi possivel descartar!\n");
                break;

            // Aguardar um turno
            case 'a':
            case 'A':
                nextTurn(&header, &queue);
                break;

            // Consultar preparo
            case 'p':
            case 'P':
                 clearScreen();
                peekIngredients(&prep);
                waitEnter();
                break;

            // Encerrar jogo
            case '0':
                running = false;
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }
    }

    // Resultado final
    printf("\n====================================\n");
    printf("             FIM DE JOGO            \n");
    printf("====================================\n");

    if(header.points >= 500)
        printf("Voce venceu!\n");
    else if(header.lifes <= 0)
        printf("Voce perdeu!\n");
    else
        printf("Partida encerrada!\n");

    printf("Pontuacao final: %d\n", header.points);
    printf("Turnos: %d\n", header.turn);
    printf("Vidas restantes: %d\n", header.lifes);

    // Liberacao das estruturas dinamicas
    cleanStack(&stack);
    cleanQueue(&queue);
    cleanInventory(&stock);
    cleanKitchen(&kitchen);

    return 0;
}