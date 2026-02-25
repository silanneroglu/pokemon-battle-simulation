#include "createfunctions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void game(Player *p1, Player *p2)
{
    printf("=*=The Pokemon War Has Started!=*=\n");

    while (controlpokemonalive(p1) && controlpokemonalive(p2))
    {
        playRound(p1, p2);
    }

    // win one
    if (controlpokemonalive(p1))
    {
        printf("\n%s won! Congrats!\n", p1->name);
    }
    else
    {
        printf("\n%s won! Congrats!\n", p2->name);
    }
}
// control pokemon alive
int controlpokemonalive(Player *p)
{
    for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
    {
        if (p->Pokemons[i].currentHP > 0)
        {
            return 1;
        }
    }
    return 0;
}

/*#include <stdio.h>
#include "createfunctions.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

void game(Player *Player1, Player *Player2)

{
    printf("=== Pokemon Savasi Basladi! ===\n\n");

    // Oyun bitene kadar devam et
    while (hasPokemonAlive(Player1) && hasPokemonAlive(Player2))
    {
        playRound(Player1, Player2);
    }

    // Kazananı belirle
    if (hasPokemonAlive(Player1))
    {
        printf("\n%s kazandi! Tebrikler!\n", Player1->name);
    }
    else
    {
        printf("\n%s kazandi! Tebrikler!\n", Player2->name);
    }
}

int hasPokemonAlive(Player *player)
{
    for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
    {
        if (player->Pokemons[i].currentHP > 0)
        {
            return 1; // En az bir canlı Pokemon var
        }
    }
    return 0; // Hiç canlı Pokemon yok
}*/