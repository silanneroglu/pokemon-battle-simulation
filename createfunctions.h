#ifndef CREATEFUNCTİONS_H
#define CREATEFUNCTİONS_H
#include "createstruct.h"

void initialize(Type *Types, Move *Moves, Pokemon *Pokemons, Player *Player1, Player *Player2);
void initializeTypes(Type *Types);
void initializeMoves(Move *Moves, Type *Types);
void initializePokemons(Pokemon *Pokemons, Type *Types, Move *Moves);
void game(Player *Player1, Player *Player2);
void playRound(Player *Player1, Player *Player2);
void applyDamage(Player *attacker, Player *defender, int attackerMoveIndex, int defenderMoveIndex, int attackerAction, int defenderAction);
double getTypeEffect(Type moveType, Type pokemonType);
int findTypeIndex(Type *Types, char *typeName);
int findMoveIndex(Move *Moves, char *moveName);
int controlpokemonalive(Player *player);
void printAvailablePokemons(Player *player);
void printPokemonMoves(Pokemon *pokemon);
void AttackFunction(Player *at, Player *def, int moveindx);

#endif