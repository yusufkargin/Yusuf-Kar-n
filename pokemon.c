#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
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
        fscanf(fptr,"%29s %29s %29s %d",(*Moves)[i].name,(*Moves)[i].type.name,cat,&(*Moves)[i].power);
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


int main(void) {
   
    
    return 0;
    
    
}