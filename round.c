#include "game.h"
void  pokemonRound(Player *p1, Player *p2, RoundLog *log, int roundNumber){
   int action[2];
    int moveChoice[2] = {-1, -1};
    int pokemonChoice[2] = {-1, -1};
    int attackCancelled[2] = {0, 0};
    char actionDetails[2][100] = {"", ""};
    Position target[2];

    Player *players[2] = {p1, p2};

    printBoard(p1, p2);
    for (int i = 0; i < 2; i++) {
        int aliveCount = 0;
       for (int j = 0; j < 6; j++) {
       if (players[i]->Pokemons[j].currentHP > 0) {
        aliveCount++;
    }
}
        do {
    printf("\n%s - Choose action:\n", players[i]->name);
    printf("1. Attack\n");
    printf("2. Change Pokemon\n");
    printf("3. Move\n");
    printf("Choice: ");
     scanf("%d", &action[i]);

        if (action[i] == 2 && aliveCount == 1) {
            printf("No other Pokemon available!\n");
        }
        } while (action[i] < 1 || action[i] > 3 ||
         (action[i] == 2 && aliveCount == 1));
    
}
    for (int i = 0; i < 2; i++) {
       Pokemon *active =&players[i]->Pokemons[players[i]->currentIndex-1];
       if (action[i] == 1) {
       printf("\n%s's moves:\n", active->name);
       for (int j = 0; j < 4; j++) {
       printf("%d. %s (Range: %d)\n",j + 1,active->moves[j].name,active->moves[j].range);
 }

    do {
    printf("Choose a move (1-4): ");
    scanf("%d", &moveChoice[i]);
     } while (moveChoice[i] < 1 || moveChoice[i] > 4);
       moveChoice[i]--;

        }
        else if (action[i] == 2) {
        printf("\nAvailable Pokemon:\n");
       for (int j = 0; j < 6; j++) {
    if (players[i]->Pokemons[j].currentHP > 0 &&
    j != players[i]->currentIndex-1) {
     printf("%d. %s (HP: %d)\n",j + 1,players[i]->Pokemons[j].name,players[i]->Pokemons[j].currentHP);
}
 }
   do {
    printf("Choose Pokemon (1-6): ");
    scanf("%d", &pokemonChoice[i]);
    if (pokemonChoice[i] == players[i]->currentIndex) {
    printf("This Pokemon is already active! Choose another Pokemon.\n");
}

} while (pokemonChoice[i] < 1 ||
         pokemonChoice[i] > 6 ||
         players[i]->Pokemons[pokemonChoice[i] - 1].currentHP <= 0 ||
         pokemonChoice[i]  == players[i]->currentIndex);
       
        }
          
        else if (action[i] == 3) {
          int valid;

        do {
        valid = 1;

        printf("\nEnter new X coordinate (0-9): ");
        scanf("%d", &target[i].x);

        printf("Enter new Y coordinate (0-9): ");
        scanf("%d", &target[i].y);

        if (target[i].x < 0 || target[i].x > 9 ||
        target[i].y < 0 || target[i].y > 9) {
        valid = 0;
        }

        else if (target[i].x == players[1-i]->position.x &&target[i].y == players[1-i]->position.y) {
        valid = 0;
        }else {
        int distance = calculateDistance(
        players[i]->position, target[i]);

        if (distance < 1 || distance > 3) {
        valid = 0;
        }
    }

        if (!valid) {
         printf("Invalid position! Try again.\n");
        }

        } while (!valid);
    }
}
      for (int i = 0; i < 2; i++) {
       if (action[i] == 2) {
     players[i]->currentIndex = pokemonChoice[i]; 
     snprintf(actionDetails[i], sizeof(actionDetails[i]),"%s changed Pokemon to %s",players[i]->name,players[i]->Pokemons[players[i]->currentIndex-1].name);
     printf("\n%s changed Pokemon to %s!\n",
    players[i]->name,
    players[i]->Pokemons[players[i]->currentIndex-1].name);
        }
    }
     int first = 0;
    int second = 1;

    Pokemon *pokemon1 =&p1->Pokemons[p1->currentIndex-1];

    Pokemon *pokemon2 = &p2->Pokemons[p2->currentIndex-1];

    if (pokemon2->speed > pokemon1->speed) {
        first = 1;
        second = 0;
    }

    int order[2] = {first, second};
     for (int k = 0; k < 2; k++) {
     int i = order[k];
     if (action[i] == 3) {
     if (target[i].x == players[1 - i]->position.x &&
     target[i].y == players[1 - i]->position.y) {
     printf("%s's movement was cancelled! ""The target position is occupied.\n",players[i]->name);
     snprintf(actionDetails[i], sizeof(actionDetails[i]),"%s's movement was cancelled",players[i]->name);
    }
    else {
    players[i]->position = target[i];
    snprintf(actionDetails[i], sizeof(actionDetails[i]),"%s moved to (%d,%d)",players[i]->name,target[i].x, target[i].y);
    printf("%s moved to (%d,%d).\n",
    players[i]->name,
    target[i].x,
    target[i].y);
     }
  }
 }
 for (int k = 0; k < 2; k++) {
     int i = order[k];
     if (action[i] == 1 && attackCancelled[i] == 0) {
     Pokemon *attacker =&players[i]->Pokemons[players[i]->currentIndex-1];
         Pokemon *defender =&players[1 - i]->Pokemons[players[1 - i]->currentIndex-1];
        if (attacker->currentHP <= 0) {
                continue;
    }
        if (!hasAlive(players[1 - i])) {
            continue;
        }
        int damage = applyDamage(attacker, defender,
    &attacker->moves[moveChoice[i]],
    players[i]->position,
    players[1 - i]->position);

snprintf(actionDetails[i], sizeof(actionDetails[i]),"%s used %s (%d damage)",attacker->name,attacker->moves[moveChoice[i]].name,damage);
        if (defender->currentHP <= 0) {
        printf("%s fainted!\n", defender->name);
        attackCancelled[1 - i] = 1;
        if (action[1 - i] == 1 && actionDetails[1 - i][0] == '\0') {
    snprintf(actionDetails[1 - i],sizeof(actionDetails[1 - i]),"%s fainted and could not attack",defender->name);
}

        int found = 0;
       for (int j = 0; j < 6; j++) {
       if (players[1 - i]->Pokemons[j].currentHP > 0) {
         players[1 - i]->currentIndex = j+1;
         printf("%s sent out %s!\n",players[1 - i]->name,players[1 - i]->Pokemons[j].name);

        found = 1;
        break;
     }
}
        if (!found) {
     printf("%s has no Pokemon left!\n",players[1 - i]->name);   
                }
            }
        }
    }

    printf("\n--- End of Round %d ---\n", roundNumber);
    

    log->roundNumber = roundNumber;
    snprintf(log->summary, sizeof(log->summary),"%s, %s",actionDetails[0], actionDetails[1]);
 
}
void game(Player *p1, Player *p2){
    RoundLog *history=NULL;
    int rounds=0;
    while(hasAlive(p1)&&hasAlive(p2)){
       
        RoundLog *tmp=realloc(history,(rounds+1)*sizeof(RoundLog));
        if(tmp==NULL){
            printf("Memory allocation failed.\n");
            free(history);
            exit(1);
        }
        history = tmp;
        pokemonRound(p1, p2, &history[rounds], rounds + 1);
        rounds++;
    }
    if(hasAlive(p1)){
        printf("WINNER: %s\n",p1->name);

    }else{
        printf("WINNER: %s\n",p2->name);
    }
    printf("Battle history:\n");
    for(int i=0; i<rounds; i++){
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }
    free(history);
}