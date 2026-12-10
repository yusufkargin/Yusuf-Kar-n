#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define round pokemonRound
#define CUR(p) ((p)->Pokemons[(p)->currentIndex - 1])
typedef struct{

char atkName[30];
char defName[30];
double multiplier;
}TypeEffect;

typedef struct{
char name[30];
TypeEffect effects[19];

}Type;

typedef enum{
SPECIAL,
PHYSICAL,
}Category;

typedef struct {
char name[30];
Type type;
Category category;
int power;
int range;
}Move;
 typedef struct {
int x ;
int y ;
 }Position;
 typedef struct {
char name[30];
Type types[2];
int maxHP;
int currentHP;
int attack;
int defense;
int spAtk;
int spDef;
int speed;
Move moves[4];
 }Pokemon;
typedef struct {
char name [30];
Pokemon Pokemons[6];
int currentIndex;
Position position;
}Player;

typedef struct {
int roundNumber;
char summary[200];
}RoundLog;
int countLines(const char *filename){
    FILE*fptr;
    fptr=fopen(filename,"r");
    if(fptr==NULL){
        printf("File could not open\n");
      exit(1);
    }
    int count=0;
    char line[256];
    while(fgets(line,sizeof(line),fptr)!=NULL){
        count++;
    }
    fclose(fptr);
    return count;
}
Type findType(Type types[18],char *name){
    for(int i=0; i<18; i++){
          if (strcmp(types[i].name, name) == 0) {
            return types[i];
        }
    }
       Type none = {0};
    if (strcmp(name, "-") == 0 ||
        strcmp(name, "None") == 0) {

        strcpy(none.name, "None");

        for (int i = 0; i < 19; i++) {
            none.effects[i].multiplier = 1.0;
        }

        return none;
    }

    printf("Unknown type: %s\n", name);
    exit(1);
 }
void initializeMoves(Type types[18],Move **Moves,int *moveCount){
    *moveCount=countLines("moves.txt");
    *Moves=malloc(*moveCount*sizeof(Move));
    if(*Moves==NULL){
        printf("Memory allocation failed\n");
        exit(1);
    }
    FILE *fptr=fopen("moves.txt","r");
    if(fptr==NULL){
        printf("File could not open.\n");
        exit(1);
    }for(int i =0; i<*moveCount; i++){
    
        char cat[30];
        char typeName[30];
        // cat=catagory
        fscanf(fptr,"%29s %29s %29s %d",(*Moves)[i].name,typeName,cat,&(*Moves)[i].power);
        (*Moves)[i].type = findType(types, typeName);
        if(strcmp(cat,"Physical")==0){
        (*Moves)[i].category=PHYSICAL;

        (*Moves)[i].range=2;

    }else{
         (*Moves)[i].category=SPECIAL;
        (*Moves)[i].range=4;
    }
  
   }
   fclose(fptr);
   
}
void initializePokemons(Type types[18],Pokemon **Pokemons, int *pokemonCount,Move *Moves, int moveCount){
    if(moveCount < 4){
    printf("Not enough moves.\n");
    exit(1);
    }
    *pokemonCount=countLines("pokemon.txt");
    *Pokemons=malloc(*pokemonCount * sizeof(Pokemon));
    if(*Pokemons==NULL){
        printf("Memory allocation failed.\n");
        exit(1);
    }
    FILE *fptr=fopen("pokemon.txt","r"); 
    if(fptr==NULL){
        printf("File could not open.\n");
        exit(1);
    }
    for(int i =0; i<*pokemonCount; i++){
         char type1[30];
         char type2[30];
    fscanf(fptr, "%29s %29s %29s %d %d %d %d %d %d ",(*Pokemons)[i].name,type1,type2,&(*Pokemons)[i].maxHP,&(*Pokemons)[i].attack,&(*Pokemons)[i].defense,&(*Pokemons)[i].spAtk,&(*Pokemons)[i].spDef,&(*Pokemons)[i].speed);
(*Pokemons)[i].currentHP=(*Pokemons)[i].maxHP;
(*Pokemons)[i].types[0] = findType(types, type1);
(*Pokemons)[i].types[1] = findType(types, type2);

for(int k=0; k<4; k++){
    int idx;
    int dub;
    do{
        idx=rand()% moveCount;
        dub=0;
        for(int j=0; j<k; j++){
            if(strcmp((*Pokemons)[i].moves[j].name,Moves[idx].name)==0){
                dub=1;
            }
        }
    }while(dub);
    (*Pokemons)[i].moves[k]=Moves[idx];
}
    }

  fclose(fptr);
    
}
void initializeTypes(Type types[18]) {

    FILE *fptr = fopen("types.txt", "r");

    if (fptr == NULL) {
        printf("File could not open.\n");
        exit(1);
    }
 for (int i = 0; i < 18; i++) {
        fscanf(fptr, "%29s", types[i].name);       

        for (int j = 0; j < 18; j++) {               
            fscanf(fptr, "%29s %lf",
                   types[i].effects[j].defName,
                   &types[i].effects[j].multiplier);
            strcpy(types[i].effects[j].atkName, types[i].name);
        }

    
        strcpy(types[i].effects[18].atkName, types[i].name);
        strcpy(types[i].effects[18].defName, "None");
        types[i].effects[18].multiplier = 1.0;
    }

    fclose(fptr);
}
   

void freeMemory(Move *Moves,Pokemon *Pokemons){
 free(Moves);
 free(Pokemons);
}
int hasAlive(const Player *p){

    for(int i=0; i<6; i++){
        if(p->Pokemons[i].currentHP>0 ){
            return 1;
        }
    }
    return 0;
}
int calculateDistance(Position p1,Position p2){
    int distance;
    distance=abs(p1.x-p2.x)+abs(p1.y-p2.y);
    return distance;
    
}
void printBoard(Player *p1,Player *p2){
    for(int y =0; y<10; y++){
        for(int x=0; x<10; x++){
            if(x==p1->position.x && y==p1->position.y ){
                printf("1");

            }else if(x==p2->position.x && y==p2->position.y){
                printf("2");
            }
            else{
                printf(".");
            }
           

        }
         printf("\n");
    }
     Pokemon *pokemon1=&p1->Pokemons[p1->currentIndex];
        printf("\n Player 1: %s \n",p1->name);
        printf("\n Pokemon: %s \n",pokemon1->name);
        printf("\n HP: %d %d \n",pokemon1->currentHP,pokemon1->maxHP);
        printf("\n Position: (%d,%d) \n",p1->position.x,p1->position.y);
         Pokemon *pokemon2=&p2->Pokemons[p2->currentIndex];
         printf("\n Player 2: %s \n",p2->name);
        printf("\n Pokemon: %s \n",pokemon2->name);
        printf("\n HP: %d %d \n",pokemon2->currentHP,pokemon2->maxHP);
        printf("\n Position: (%d,%d) \n",p2->position.x,p2->position.y);
        printf("\n Distance : %d\n",calculateDistance(p1->position,p2->position));
}
void applyDamage(Pokemon *attacker, Pokemon *defender,Move *move, Position attackerPos,Position defenderPos){
     int distance=calculateDistance(attackerPos,defenderPos);
     if(distance>move->range){
        printf("%sAttack missed.Out of range.\n",move->name);
        return;
     }
     double attack;
     double defense;
     if(move->category==PHYSICAL){
        attack=attacker->attack;
        defense=defender->defense;

     }else{
        attack=attacker->spAtk;
        defense=defender->spDef;
     }
     double typeEffect1=1.0;
     double typeEffect2=1.0;
     for(int i=0; i<19; i++){
        if(strcmp(defender->types[0].name,move->type.effects[i].defName)==0){
            typeEffect1=move->type.effects[i].multiplier;
            break;
        }
    } 
     
       for(int i=0; i<19; i++){
        if(strcmp(defender->types[1].name,move->type.effects[i].defName)==0){
            typeEffect2=move->type.effects[i].multiplier;
            break;
        }
     }
       double stab = 1.0;

    if (strcmp(move->type.name, attacker->types[0].name) == 0 ||
        strcmp(move->type.name, attacker->types[1].name) == 0) {
        stab = 1.5;
    }

    if (defense <= 0) {
        printf("Invalid defense value!\n");
        return;
    }
     double damage = (move->power * attack / defense)
  * typeEffect1 * typeEffect2 * stab;

    int finalDamage = (int)(damage + 0.5);

    if (finalDamage < 1 && damage > 0) {
        finalDamage = 1;
    }

    defender->currentHP -= finalDamage;

    if (defender->currentHP < 0) {
        defender->currentHP = 0;
    }

    printf("%s used %s!\n", attacker->name, move->name);
    printf("%s received %d damage!\n", defender->name, finalDamage);
    printf("Remaining HP: %d/%d\n",
           defender->currentHP, defender->maxHP);
}

void round(Player *p1, Player *p2, RoundLog *log, int roundNumber){
   int action[2];
    int moveChoice[2] = {-1, -1};
    int pokemonChoice[2] = {-1, -1};
    Position target[2];

    Player *players[2] = {p1, p2};

    printBoard(p1, p2);
    for (int i = 0; i < 2; i++) {
        do {
    printf("\n%s - Choose action:\n", players[i]->name);
    printf("1. Attack\n");
    printf("2. Change Pokemon\n");
    printf("3. Move\n");
    printf("Choice: ");
     scanf("%d", &action[i]);
        } while (action[i] < 1 || action[i] > 3);
    }
    for (int i = 0; i < 2; i++) {
       Pokemon *active =
       &players[i]->Pokemons[players[i]->currentIndex];
       if (action[i] == 1) {
       printf("\n%s's moves:\n", active->name);
       for (int j = 0; j < 4; j++) {
       printf("%d. %s (Range: %d)\n",
       j + 1,
     active->moves[j].name,
    active->moves[j].range);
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
    j != players[i]->currentIndex) {
     printf("%d. %s (HP: %d)\n",
     j + 1,
    players[i]->Pokemons[j].name,
    players[i]->Pokemons[j].currentHP);
}
 }
   do {
    printf("Choose Pokemon (1-6): ");
    scanf("%d", &pokemonChoice[i]);

} while (pokemonChoice[i] < 1 ||
         pokemonChoice[i] > 6 ||
         players[i]->Pokemons[pokemonChoice[i] - 1].currentHP <= 0 ||
         pokemonChoice[i] - 1 == players[i]->currentIndex);
         pokemonChoice[i]--;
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

        else if (target[i].x == players[1-i]->position.x &&
        target[i].y == players[1-i]->position.y) {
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
     printf("\n%s changed Pokemon to %s!\n",
    players[i]->name,
    players[i]->Pokemons[players[i]->currentIndex].name);
        }
    }
     int first = 0;
    int second = 1;

    Pokemon *pokemon1 =
    &p1->Pokemons[p1->currentIndex];

    Pokemon *pokemon2 =
    &p2->Pokemons[p2->currentIndex];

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
    }
    else {
    players[i]->position = target[i];
    printf("%s moved to (%d,%d).\n",
    players[i]->name,
    target[i].x,
    target[i].y);
     }
  }
 }
 for (int k = 0; k < 2; k++) {
     int i = order[k];
     if (action[i] == 1) {
     Pokemon *attacker =
     &players[i]->Pokemons[players[i]->currentIndex];
         Pokemon *defender =
        &players[1 - i]->Pokemons[
        players[1 - i]->currentIndex];
        if (attacker->currentHP <= 0) {
                continue;
    }
        if (!hasAlive(players[1 - i])) {
            continue;
        }
        applyDamage(attacker,defender,&attacker->moves[moveChoice[i]],players[i]->position,players[1 - i]->position);
        if (defender->currentHP <= 0) {
        printf("%s fainted!\n", defender->name);

        int found = 0;
       for (int j = 0; j < 6; j++) {
       if (players[1 - i]->Pokemons[j].currentHP > 0) {
         players[1 - i]->currentIndex = j;
         printf("%s sent out %s!\n",
          players[1 - i]->name,
        players[1 - i]->Pokemons[j].name);

        found = 1;
        break;
     }
}
        if (!found) {
     printf("%s has no Pokemon left!\n",
     players[1 - i]->name);
                }
            }
        }
    }

    printf("\n--- End of Round %d ---\n", roundNumber);
    printBoard(p1, p2);

    log->roundNumber = roundNumber;

    snprintf(log->summary, sizeof(log->summary),"%s: %s, %s: %s",p1->name,action[0] == 1 ? "Attack" :action[0] == 2 ? "Change Pokemon" : "Move",p2->name,
 action[1] == 1 ? "Attack" : action[1] == 2 ? "Change Pokemon" : "Move");
 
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
        round(p1, p2, &history[rounds], rounds + 1);
        rounds++;
    }
    if(hasAlive(p1)){
        printf("WİNNER: %s\n",p1->name);

    }else{
        printf("WİNNER: %s\n",p2->name);
    }
    printf("Battle history:\n");
    for(int i=0; i<rounds; i++){
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }
    free(history);
}
void initialize(Type Types[18],Move **Moves,int *moveCount,Pokemon **Pokemons,int *pokemonCount,Player *p1,Player *p2){
      srand(time(NULL));
    
initializeTypes(Types);
initializeMoves(Types,Moves,moveCount);
initializePokemons(Types,Pokemons,pokemonCount,*Moves,*moveCount);
if(*pokemonCount<6){
    printf("Not enough Pokemons.\n");
     exit(1);
}
strcpy(p1->name,"Player1");
strcpy(p2->name,"Player2");

Player*players[2]={p1,p2};
for(int p=0; p<2; p++){
 for (int k = 0; k < 6; k++) {
    int idx;
    int dup;
    do {
    idx = rand() % *pokemonCount;
    dup = 0;
    for (int j = 0; j < k; j++) {
    if (strcmp(players[p]->Pokemons[j].name, (*Pokemons)[idx].name) == 0) {
    dup = 1;
    }
}
    } while (dup);
    players[p]->Pokemons[k] = (*Pokemons)[idx];
    }
    players[p]->currentIndex = 1;
    }
    p1->position.x = 0;
    p1->position.y = 4;
    p2->position.x = 9;
    p2->position.y = 4;
}
   
int main(void) {
   
    
    return 0;
    
    
}