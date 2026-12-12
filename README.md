# Yusuf-Kar-n
C project
 Pokemon Battle Game

Project Description

This project is a two-player, turn-based Pokemon strategy game developed in C for the Computer Programming III course.

Each player has six randomly selected Pokemon and competes on a 10x10 game board. Players can attack, change their active Pokemon, or move to another position.

 Features

Two-player turn-based gameplay
Random Pokemon and move selection
Physical and special attacks
Type effectiveness and damage calculation
Movement and attack range validation
Automatic replacement of fainted Pokemon
Battle history
Dynamic memory management

 Project Files

`pokemon.c` – Main function
`game.h` – Structures and function declarations
`initialize.c` – Data loading and game initialization
`board.c` – Game board and distance calculation 
`combat.c` – Damage calculation
`round.c` – Round management and game logic
`pokemon.txt` – Pokemon data
`moves.txt` – Move data
`types.txt` – Type effectiveness data
`report.pdf` – Project report

Compilation

A GCC compiler is required to compile the project.

```bash
gcc -Wall -Werror -Wextra *.c -o project
```

## Running the Game

On Windows:

```powershell
.\project.exe
```

On Linux:

```bash
./project
```

All three TXT data files must be located in the working directory.

Winning Condition

The game continues until one player has no remaining Pokemon with positive HP. The winner and battle history are displayed at the end of the game.