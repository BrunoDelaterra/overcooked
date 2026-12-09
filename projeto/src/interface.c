#include "interface.h"
#include "receitas.h"
#include <stdio.h>


void printHeader(struct header *header){
        printf("\n====================================\n");
        printf("\n          Caos na Cozinha          \n");
        printf("\n====================================\n");

        printf("Turno: %d\n", header->turn);
        printf("Pontos: %d\n", header->points);
        printf("Vidas: %d\n", header->lifes);

        printf("\n====================================\n");
}

void printStack(struct stack *stack){
        printf("\n====================================\n");
        printf("\n               Bancada              \n");
        printf("\n====================================\n");
        
        struct nodeP *aux = stack->top;

        if(aux == NULL){
            printf("Bancada vazia!\n");
            return;
        }

        while(aux != NULL){
            printf("| %-13s | \n", getRecipe(aux->recipe.type));
            printf("\n------------------------------------\n");
            aux = aux->next;
        }
}

void printInventory(struct list1 *estoque){
    struct nodeL1 *aux = estoque->head;
    int i = 1;

    printf("\n====================================\n");
    printf("              ESTOQUE               \n");
    printf("====================================\n");

    if(aux == NULL){
        printf("Estoque vazio!\n");
        return;
    }

    while(aux != NULL){
        printf("%d - %s: %d unidades\n",i,
               getIngredient(aux->ingredient.type),
               aux->quantity);

        aux = aux->next;
        i++;
    }
}

void printInventoryMenu(){
    printf("\n------------------------------------\n");
    printf("[1] Separar ingredientes\n");
    printf("[0] Voltar\n");
    printf("====================================\n");
    printf("Opcao: ");
}

void printOrder(struct queue *queue, struct header *header){
    printf("\n====================================\n");
    printf("          PEDIDOS PENDENTES         \n");
    printf("====================================\n");

    struct nodeF *aux = queue->head;

    if(aux == NULL){
        printf("Nenhum pedido pendente!\n");
        return;
    }

    while(aux != NULL){
        printf("#%02d %-12s [%d turnos]\n",aux->request.id,getRecipe(aux->request.plate),
                turnToComplete(header->turn, aux->request.turn));
        
                aux = aux->next;
    }
}

void printMenu(void){

    printf("\n====================================\n");
    printf("                MENU                \n");
    printf("====================================\n");

    printf("[1] Consultar pedidos\n");
    printf("[2] Consultar estoque\n");
    printf("[3] Entregar prato\n");
    printf("[4] Iniciar preparacao\n");
    printf("[5] Cortar ingrediente\n");
    printf("[6] Cozinhar ingrediente\n");
    printf("[7] Cozinhar sopa\n");
    printf("[8] Montar prato\n");
    printf("[9] Descartar prato\n");

    printf("[w] Avancar estacao\n");
    printf("[s] Voltar estacao\n");
    printf("[a] Aguardar turno\n");
    printf("[p] Consultar preparo\n");
    printf("[0] Encerrar jogo\n");

    printf("====================================\n");
}

void printGameInterface(struct header *header,struct queue *queue){

    printHeader(header);
    printOrder(queue,header);
    printMenu();
}

void peekIngredients(struct preparation *prep){

    if(!prep->active){
        printf("Nenhum preparo ativo!\n");
        return;
    }

    printf("\n====================================\n");
    printf("            PREPARO ATIVO           \n");
    printf("====================================\n");

    printf("Receita: %s\n", getRecipe(prep->recipe.type));

    for(int i = 0; i < prep->recipe.quantity; i++){

        enum IngredientType type = prep->recipe.ingredients[i].type;

        printf("\n%s x%d\n",
               getIngredient(type),
               prep->recipe.ingredients[i].quantity);

        if(prep->recipe.ingredients[i].needCut){
            printf("Corte: %s\n",
                prep->cutDone[type] ? "Concluido" : "Pendente");
        }

        if(prep->recipe.ingredients[i].needCook){
            printf("Cozimento: %s\n",
                prep->cookDone[type] ? "Concluido" : "Pendente");
        }
    }

    if(prep->recipe.needSoupCook){
        printf("\nCozimento da sopa: %s\n",
            prep->soupCooked ? "Concluido" : "Pendente");
    }

    printf("====================================\n");
}

void clearScreen(){
    printf("\033[2J\033[H");
}

void waitEnter(){
    int c;

    // Limpa o buffer da entrada anterior
    while((c = getchar()) != '\n' && c != EOF);

    printf("\nPressione ENTER para voltar...");
    getchar();
}

void printPreparation(struct preparation *prep){

    printf("\n====================================\n");
    printf("           PREPARO ATIVO             \n");
    printf("====================================\n");

    if(!prep->active){
        printf("Nenhum prato em preparacao.\n");
        return;
    }

    printf("Receita: %s\n\n", getRecipe(prep->recipe.type));

    printf("[X] Separar ingredientes\n");

    for(int i = 0; i < prep->recipe.quantity; i++){

        enum IngredientType type = prep->recipe.ingredients[i].type;

        // Exibe as operacoes de corte
        if(prep->recipe.ingredients[i].needCut){
            printf("[%c] Cortar %s\n",
                prep->cutDone[type] ? 'X' : ' ',
                getIngredient(type));
        }

        // Exibe as operacoes de cozimento
        if(prep->recipe.ingredients[i].needCook){
            printf("[%c] Cozinhar %s\n",
                prep->cookDone[type] ? 'X' : ' ',
                getIngredient(type));
        }
    }

    // Exibe o cozimento da sopa
    if(prep->recipe.needSoupCook){
        printf("[%c] Cozinhar sopa\n",
            prep->soupCooked ? 'X' : ' ');
    }

    printf("[ ] Montar prato\n");

    printf("====================================\n");
}

void inventoryInterface(struct list1 *stock, struct preparation *prep,
    struct header *header, struct queue *queue,
    struct nodeL2 *currentStation){

    char stockOption;
    int selectedRecipe;

    clearScreen();
    printInventory(stock);

    // Verifica se esta na estacao Estoque
    if(!verifyStation(currentStation, Estoque)){
        waitEnter();
        return;
    }

    printInventoryMenu();

    if(scanf(" %c", &stockOption) != 1)
        return;

    if(stockOption == '0')
        return;

    if(stockOption != '1'){
        printf("Opcao invalida!\n");
        waitEnter();
        return;
    }

    clearScreen();

    printf("\n====================================\n");
    printf("         SELECIONAR RECEITA         \n");
    printf("====================================\n");

    for(int i = 0; i < NUM_RECIPES; i++){
        printf("[%d] %s\n", i, getRecipe(recipes[i].type));
    }

    printf("Selecione uma receita: ");

    if(scanf("%d", &selectedRecipe) != 1){
        printf("Entrada invalida!\n");
        waitEnter();
        return;
    }

    if(selectedRecipe < 0 || selectedRecipe >= NUM_RECIPES){
        printf("Receita invalida!\n");
        waitEnter();
        return;
    }

    if(startPreparation(prep, &recipes[selectedRecipe],
        stock, header, queue, currentStation)){

        printf("Ingredientes separados com sucesso!\n");
    }
    else{
        printf("Nao foi possivel iniciar o preparo!\n");
    }

    waitEnter();
}

void refreshScreen(struct preparation *prep){
    clearScreen();
    printPreparation(prep);
}