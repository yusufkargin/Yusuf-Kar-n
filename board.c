#include "game.h"
int calculateDistance(Position p1,Position p2){
    int distance;
    distance=abs(p1.x-p2.x)+abs(p1.y-p2.y);
    return distance;
    
}
void printBoard(Player *p1,Player *p2){
    printf("  ");

    for(int x = 0; x < 10; x++){
        printf("%d ", x);
    }
    printf("\n");

    for(int y = 0; y < 10; y++){
        printf("%d ", y);

        for(int x = 0; x < 10; x++){
            if(x==p1->position.x && y==p1->position.y ){
                printf("1 ");

            }else if(x==p2->position.x && y==p2->position.y){
                printf("2 ");
            }
            else{
                printf(". ");
            }
           

        }
         printf("\n");
    }
     Pokemon *pokemon1=&p1->Pokemons[p1->currentIndex-1];
        printf("\n Player 1: %s \n",p1->name);
        printf("\n Pokemon: %s \n",pokemon1->name);
        printf("\n HP: %d %d \n",pokemon1->currentHP,pokemon1->maxHP);
        printf("\n Position: (%d,%d) \n",p1->position.x,p1->position.y);
         Pokemon *pokemon2=&p2->Pokemons[p2->currentIndex-1];
         printf("\n Player 2: %s \n",p2->name);
        printf("\n Pokemon: %s \n",pokemon2->name);
        printf("\n HP: %d %d \n",pokemon2->currentHP,pokemon2->maxHP);
        printf("\n Position: (%d,%d) \n",p2->position.x,p2->position.y);
        printf("\n Distance : %d\n",calculateDistance(p1->position,p2->position));
}