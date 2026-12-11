#include "game.h"
int main() {
 
    Type types[18];

    Move *Moves = NULL;
    Pokemon *Pokemons = NULL;

    int moveCount = 0;
    int pokemonCount = 0;

    Player p1, p2;

    srand(time(NULL));

    initialize(types, &Moves, &moveCount,
               &Pokemons, &pokemonCount, &p1, &p2);

    game(&p1, &p2);

    freeMemory(Moves, Pokemons);
    return 0;
    
    
}