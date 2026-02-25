#include <stdio.h>
#include "createfunctions.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "createstruct.h"
#define MAX_TYPES 18           // Gerçek tip sayısı (Normal, Fire, Water, vb.)
#define MAX_TYPES_WITH_NONE 19 // None tipi dahil toplam tip sayısı
#define MAX_MOVES 486
#define MAX_POKEMONS 1015

int main()
{
    // Rastgele sayı üreteci için seed ayarla
    srand(time(NULL));
 
    static Type Types[MAX_TYPES_WITH_NONE]; // 18 tip + None tipi = 19 tip
    static Move Moves[MAX_MOVES];           // 486 hareket
    static Pokemon Pokemons[MAX_POKEMONS];  // 1015 Pokemon
    
    Player Player1;                         // 1. oyuncu
    Player Player2;                         // 2. oyuncu
    

    initialize(Types, Moves, Pokemons, &Player1, &Player2);

    // Oyunu başlat
    printf("Oyun baslatiliyor...\n");
    
    game(&Player1, &Player2);

    printf("Program sonlandi.\n");
    return 0;
}