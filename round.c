

#include <stdio.h>
#include "createfunctions.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

void playRound(Player *p1, Player *p2)
{
    int p1act, p2act;
    int p1Movindx = -1;
    int p2Movindx = -1;
    int p1Pokindx = -1;
    int p2Pokindx = -1;

    // player1
    printf("\n--- %s's Turn---\n", p1->name);
    printf("Active Pokemon: %s (HP: %d/%d) (Speed:%d)\n",
           p1->Pokemons[p1->currentIndex].name,
           p1->Pokemons[p1->currentIndex].currentHP,
           p1->Pokemons[p1->currentIndex].maxHP,
           p1->Pokemons[p1->currentIndex].speed);
    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("Enter your choice: ");
    scanf("%d", &p1act);

    while (!(p1act == 1 || p1act == 2))
    {
        printf("Invalid choice, enter again!\n");
        printf("1 - Attack\n");
        printf("2 - Change Pokemon\n");
        printf("Enter your choice: ");
        scanf("%d", &p1act);
    }
    //move list
    if (p1act == 1)
    {
        
        printPokemonMoves(&p1->Pokemons[p1->currentIndex]);
        printf("Choose a Move: ");
        scanf("%d", &p1Movindx);
        while (!(p1Movindx >= 1 && p1Movindx <= 4))
        {
            printf("Invalid choice, enter again!\n");
            printf("Choose a Move:  ");
            scanf("%d", &p1Movindx);
        }
        p1Movindx--; 
    }
    else if (p1act == 2) // chanege pokemon
    {
        printAvailablePokemons(p1);
        printf("Choose a Pokemon: ");
        scanf("%d", &p1Pokindx);
        while (p1Pokindx < 1 || p1Pokindx > 6 || p1->Pokemons[p1Pokindx - 1].currentHP <= 0)
        {
            printf("Invalid selection! Please select a live Pokemon (1-6):\n");
            printf("Choose a Pokemon: ");
            scanf("%d", &p1Pokindx);
        }
        p1Pokindx--; 
        p1->currentIndex = p1Pokindx;
    }

    // player2
    printf("\n--- %s's Turn---\n", p2->name);
    printf("Active Pokemon: %s (HP: %d/%d) (Speed:%d)\n",
           p2->Pokemons[p2->currentIndex].name,
           p2->Pokemons[p2->currentIndex].currentHP,
           p2->Pokemons[p2->currentIndex].maxHP,
           p2->Pokemons[p2->currentIndex].speed);
    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("Enter your choice: ");
    scanf("%d", &p2act);
    while (!(p2act == 1 || p2act == 2))
    {
        printf("Invalid choice, enter again!\n");
        printf("1 - Attack\n");
        printf("2 - Change Pokemon\n");
        printf("Enter your choice: ");
        scanf("%d", &p2act);
    }

    if (p2act == 1)
    {
        
        printPokemonMoves(&p2->Pokemons[p2->currentIndex]);
        printf("Choose a Move: ");
        scanf("%d", &p2Movindx);
        while (!(p2Movindx >= 1 && p2Movindx <= 4))
        {
            printf("Invalid choice, enter again!\n");
            printf("Choose a Move:  ");
            scanf("%d", &p2Movindx);
        }
        p2Movindx--; 
    }
    else if (p2act == 2)
    {
        
        printAvailablePokemons(p2);
        printf("Choose a Pokemon: ");
        scanf("%d", &p2Pokindx);
        while (p2Pokindx < 1 || p2Pokindx > 6 || p2->Pokemons[p2Pokindx - 1].currentHP <= 0)
        {
            printf("Invalid selection! Please select a live Pokemon (1-6):\n");
            printf("Choose a Pokemon: ");
            scanf("%d", &p2Pokindx);
        }
        p2Pokindx--; 
        p2->currentIndex = p2Pokindx;
    }

    // apply damege
    applyDamage(p1, p2, p1Movindx, p2Movindx, p1act, p2act);
}
//movelist
void printPokemonMoves(Pokemon *p)
{
    printf("Current Movements:\n");
    for (int i = 0; i < MAX_MOVES_PER_POKEMON; i++)
    {
        printf("%d - %s (%s, %s, %.0f power)\n",
               i + 1,
               p->moves[i].name,
               p->moves[i].type.name,
               (p->moves[i].category == PHYSICAL) ? "Physical" : "Special",
               p->moves[i].power);
    }
}
//current pokemons
void printAvailablePokemons(Player *p)
{
    printf("Current Pokemons:\n");
    for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
    {
        if (p->Pokemons[i].currentHP > 0)
        {
            printf("%d - %s (HP: %d/%d) (hız:%d)\n",
                   i + 1,
                   p->Pokemons[i].name,
                   p->Pokemons[i].currentHP,
                   p->Pokemons[i].maxHP,
                   p->Pokemons[i].speed);
        }
    }
}





/*#include <stdio.h>
#include "createfunctions.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

void playRound(Player *Player1, Player *Player2)
{
   int player1Action, player2Action;
   int player1MoveIndex = -1, player2MoveIndex = -1;
   int player1PokemonIndex = -1, player2PokemonIndex = -1;

   // Player1'den hamle al
   printf("\n--- %s'in Sirasi ---\n", Player1->name);
   printf("Aktif Pokemon: %s (HP: %d/%d) (hız:%d)\n",
          Player1->Pokemons[Player1->currentIndex].name,
          Player1->Pokemons[Player1->currentIndex].currentHP,
          Player1->Pokemons[Player1->currentIndex].maxHP,
          Player1->Pokemons[Player1->currentIndex].speed);
   printf("1 - Saldır\n");
   printf("2 - Pokemon Degistir\n");
   printf("Seciminiz: ");
   scanf("%d", &player1Action);

   while (!(player1Action == 1 || player1Action == 2))
   {
       printf("Gecersiz secim, tekrar giriniz!\n");
       printf("1 - Saldır\n");
       printf("2 - Pokemon Degistir\n");
       printf("Seciminiz: ");
       scanf("%d", &player1Action);
   }

   if (player1Action == 1)
   {
       // Saldırı seçildi - hareket listesini göster
       printPokemonMoves(&Player1->Pokemons[Player1->currentIndex]);
       printf("Hareket seciniz: ");
       scanf("%d", &player1MoveIndex);
       while (!(player1MoveIndex >= 1 && player1MoveIndex <= 4))
       {
           printf("Gecersiz secim, tekrar giriniz!\n");
           printf("Hareket seciniz: ");
           scanf("%d", &player1MoveIndex);
       }
       player1MoveIndex--; // 1-4 arası girdi, 0-3 arası indeks
   }
   else if (player1Action == 2)
   {
       // Pokemon değiştir
       printAvailablePokemons(Player1);
       printf("Pokemon seciniz: ");
       scanf("%d", &player1PokemonIndex);
       while (!(player1PokemonIndex >= 1 && player1PokemonIndex <= 6))
       {
           printf("Gecersiz secim, tekrar giriniz!\n");
           printf("Pokemon seciniz: ");
           scanf("%d", &player1PokemonIndex);
       }
       player1PokemonIndex--; // 1-6 arası girdi, 0-5 arası indeks
       Player1->currentIndex = player1PokemonIndex;
   }

   // Player2'den hamle al
   printf("\n--- %s'in Sirasi ---\n", Player2->name);
   printf("Aktif Pokemon: %s (HP: %d/%d) (hız:%d)\n",
          Player2->Pokemons[Player2->currentIndex].name,
          Player2->Pokemons[Player2->currentIndex].currentHP,
          Player2->Pokemons[Player2->currentIndex].maxHP,
          Player2->Pokemons[Player2->currentIndex].speed);
   printf("1 - Saldır\n");
   printf("2 - Pokemon Degistir\n");
   printf("Seciminiz: ");
   scanf("%d", &player2Action);
   while (!(player2Action == 1 || player2Action == 2))
   {
       printf("Gecersiz secim, tekrar giriniz!\n");
       printf("1 - Saldır\n");
       printf("2 - Pokemon Degistir\n");
       printf("Seciminiz: ");
       scanf("%d", &player2Action);
   }

   if (player2Action == 1)
   {
       // Saldırı seçildi - hareket listesini göster
       printPokemonMoves(&Player2->Pokemons[Player2->currentIndex]);
       printf("Hareket seciniz: ");
       scanf("%d", &player2MoveIndex);
       while (!(player2MoveIndex >= 1 && player2MoveIndex <= 4))
       {
           printf("Gecersiz secim, tekrar giriniz!\n");
           printf("Hareket seciniz: ");
           scanf("%d", &player2MoveIndex);
       }
       player2MoveIndex--; // 1-4 arası girdi, 0-3 arası indeks
   }
   else if (player2Action == 2)
   {
       // Pokemon değiştir
       printAvailablePokemons(Player2);
       printf("Pokemon seciniz: ");
       scanf("%d", &player2PokemonIndex);
       while (!(player2PokemonIndex >= 1 && player2PokemonIndex <= 6))
       {
           printf("Gecersiz secim, tekrar giriniz!\n");
           printf("Pokemon seciniz: ");
           scanf("%d", &player2PokemonIndex);
       }
       player2PokemonIndex--; // 1-6 arası girdi, 0-5 arası indeks
       Player2->currentIndex = player2PokemonIndex;
   }

   // Hasarı hesapla ve uygula
   applyDamage(Player1, Player2, player1MoveIndex, player2MoveIndex, player1Action, player2Action);
}

void printPokemonMoves(Pokemon *pokemon)
{
    printf("Mevcut Hareketler:\n");
    for (int i = 0; i < MAX_MOVES_PER_POKEMON; i++)
    {
        printf("%d - %s (%s, %s, %.0f guc)\n",
               i + 1,
               pokemon->moves[i].name,
               pokemon->moves[i].type.name,
               (pokemon->moves[i].category == PHYSICAL) ? "Fiziksel" : "Ozel",
               pokemon->moves[i].power);
    }
}

void printAvailablePokemons(Player *player)

{
    printf("Mevcut Pokemon'lar:\n");
    for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
    {
        if (player->Pokemons[i].currentHP > 0)
        {
            printf("%d - %s (HP: %d/%d) (hız:%d)\n",
                   i + 1,
                   player->Pokemons[i].name,
                   player->Pokemons[i].currentHP,
                   player->Pokemons[i].maxHP,
                   player->Pokemons[i].speed);
        }
    }
}*/