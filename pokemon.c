#include <stdio.h>
 
typedef struct{

char attackName[20];
char defName[20];
double multiplier;
}TypeEffect;

typedef struct{
char name[20];
TypeEffect effects[19];

}Type;

typedef enum{
SPECIAL,
PHYSICAL,
}Category;

typedef struct {
char name[20];
Type types;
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
int maxHp;
int currentHp;
int attack;
int deffans;
int spAtk;
int spDef;
int speed;
Move moves[4];
 }Pokemon;
typedef struct {
char name [20];
Pokemon pokemon[6];
int currentIndex;
Position position;
}Player;
int main(void) {
    
    
    
    
    
    return 0;
}