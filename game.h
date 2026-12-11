#ifndef GAME_H
#define GAME_H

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
char summary[256];
}RoundLog;

int countLines(const char *filename);
Type findType(Type types[18],char *name);
void initializeMoves(Type types[18],Move **Moves,int *moveCount);
void initializePokemons(Type types[18],Pokemon **Pokemons, int *pokemonCount,Move *Moves, int moveCount);
void initializeTypes(Type types[18]);
void freeMemory(Move *Moves,Pokemon *Pokemons);
int hasAlive(const Player *p);
int calculateDistance(Position p1,Position p2);
void printBoard(Player *p1,Player *p2);
int applyDamage(Pokemon *attacker, Pokemon *defender,Move *move, Position attackerPos,Position defenderPos);
void pokemonRound(Player *p1, Player *p2, RoundLog *log, int roundNumber);
void game(Player *p1, Player *p2);
void initialize(Type Types[18],Move **Moves,int *moveCount,Pokemon **Pokemons,int *pokemonCount,Player *p1,Player *p2);

#endif
