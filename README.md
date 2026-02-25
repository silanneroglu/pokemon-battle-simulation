# Pokémon Battle Game (C Language)

A terminal-based Pokémon battle simulation developed in C.  
The project implements structured programming using `struct`, modular file organization, and file-based data loading.

## Features

- Turn-based battle system between two players
- Pokémon, move, and type definitions using `struct`
- Damage calculation logic with type effectiveness
- Reading Pokémon and move data from text files
- Modular design with header files and multiple C source files
- Round-based combat system

## Tech Stack

- C Programming Language
- Structured Programming
- Header Files (.h)
- File I/O (reading from .txt files)
- GCC (for compilation)

## Project Structure

- `pokemongame.c` → Main game logic
- `round.c` → Round management
- `applydamage.c` → Damage calculation
- `createfunctions.h` → Function declarations
- `createstruct.h` → Struct definitions
- `pokemon.txt`, `moves.txt`, `types.txt` → Data files

## How to Run

1. Compile the project:
2. Run:

## What I Practiced

- Designing structured systems using `struct`
- Separating logic into modular C files
- Implementing turn-based game mechanics
- Working with file input for dynamic game data
