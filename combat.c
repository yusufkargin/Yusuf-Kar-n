#include "game.h"
int hasAlive(const Player *p){

    for(int i=0; i<6; i++){
        if(p->Pokemons[i].currentHP>0 ){
            return 1;
        }
    }
    return 0;
}
int applyDamage(Pokemon *attacker, Pokemon *defender,Move *move, Position attackerPos,Position defenderPos){
     int distance=calculateDistance(attackerPos,defenderPos);
     if(distance>move->range){
        printf("%sAttack missed.Out of range.\n",move->name);
        return 0;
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
        return 0;
    }
     double damage = (move->power * attack / defense)* typeEffect1 * typeEffect2 * stab;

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
    printf("Remaining HP: %d/%d\n",defender->currentHP, defender->maxHP);
    return finalDamage;
}