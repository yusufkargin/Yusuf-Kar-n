#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define round pokemonRound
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
void round(Player *p1, Player *p2, RoundLog *log, int roundNumber){
    (void)p1;
    log->roundNumber=roundNumber;
    strcpy(log->summary,"test");
    if(roundNumber==3){
        for(int i=0; i<6; i++){
            p2->Pokemons[i].currentHP=0;
        }
    }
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