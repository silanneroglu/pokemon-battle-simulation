#include "createfunctions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_TYPES 18
#define MAX_TYPES_WITH_NONE 19
#define MAX_MOVES 486
#define MAX_POKEMONS 1015

void initialize(Type *type, Move *moves, Pokemon *pokemons, Player *p1, Player *p2)
{

    initializeTypes(type);
    initializeMoves(moves, type);
    initializePokemons(pokemons, type, moves);

    // Start Player1
    printf("Enter Player1 name: ");
    char name1[50];
    scanf("%49s", name1);
    strcpy(p1->name, name1);
    //first pokemon active
    p1->currentIndex = 0;

    // 6 Pokemon randomly added to Player1
    int usedpokemonsindx[MAX_POKEMONS] = {0};

    for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
    {
        int randomindx = rand() % MAX_POKEMONS;

        while (usedpokemonsindx[randomindx])
        {
            randomindx = rand() % MAX_POKEMONS;
        }

        p1->Pokemons[i] = pokemons[randomindx];
        usedpokemonsindx[randomindx] = 1;
    }

    // Start Player2
    printf("Enter Player2 name: ");
    char name2[50];
    scanf("%49s", name2);
    strcpy(p2->name, name2);
    // first pokemon is active
    p2->currentIndex = 0;

    // 6 Pokemon randomly added to Player2
    int usedIndices2[MAX_POKEMONS] = {0};

    for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
    {
        int randomIndex = rand() % MAX_POKEMONS;

        while (usedIndices2[randomIndex])
        {
            randomIndex = rand() % MAX_POKEMONS;
        }

        p2->Pokemons[i] = pokemons[randomIndex];
        usedIndices2[randomIndex] = 1;
    }
}

void initializeTypes(Type *types)
{
    FILE *file = fopen("types.txt", "r");

    char line[200];
    int typeindex = -1;
    int effectno = 0;
    int lineno = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        // turn string version
        int sizeline = strlen(line);
        if (sizeline > 0 && line[sizeline - 1] == '\n')
        {
            line[sizeline - 1] = '\0';
        }
        lineno++;

        // a new type starts every 19 lines
        if ((lineno - 1) % 19 == 0)
        {
            typeindex++;
            effectno = 0;
            strcpy(types[typeindex].name, line);
        }
        else
        {
            // effect multiplier contains
            char defname[50];
            double multiplier;
            int control = sscanf(line, "%s %lf", defname, &multiplier);
            if (control != 4)
            {
                continue;
            }

            strcpy(types[typeindex].effects[effectno].atkName, types[typeindex].name);
            strcpy(types[typeindex].effects[effectno].defName, defname);
            types[typeindex].effects[effectno].multiplier = multiplier;

            effectno++;
        }
    }

    // create the none for don't have a second type
    if (MAX_TYPES < MAX_TYPES_WITH_NONE)
    {

        strcpy(types[MAX_TYPES].name, "None");
        // The None type is 1.0 effective
        for (int i = 0; i < MAX_TYPES; i++)
        {
            strcpy(types[MAX_TYPES].effects[i].atkName, "None");
            strcpy(types[MAX_TYPES].effects[i].defName, types[i].name);
            types[MAX_TYPES].effects[i].multiplier = 1.0;
        }
    }

    fclose(file);
}

void initializeMoves(Move *moves, Type *types)
{

    FILE *file = fopen("moves.txt", "r");

    if (file == NULL)
    {
        printf("EROR with move text");
        return;
    }

    char line[200];
    int moveindex = 0;

    while (fgets(line, sizeof(line), file) && moveindex < MAX_MOVES)
    {
        char movename[50];
        char typename[50];
        char category[50];
        double power;

        int control = sscanf(line, "%s %s %s %lf", movename, typename, category, &power);
        if (control != 4)
        {
            continue;
        }
        strcpy(moves[moveindex].name, movename);
        int t = findTypeIndex(types, typename);
        if (t >= 0)
            moves[moveindex].type = types[t];
        else
            // if type not found use the first type
            moves[moveindex].type = types[0];
        // specify the category
        if (strcmp(category, "Physical") == 0)
        {
            moves[moveindex].category = PHYSICAL;
        }
        else
        {
            moves[moveindex].category = SPECIAL;
        }

        moves[moveindex].power = power;

        moveindex++;
    }

    fclose(file);
}

void initializePokemons(Pokemon *pokemons, Type *types, Move *moves)
{
    FILE *file = fopen("pokemon.txt", "r");

    if (file == NULL)
    {
        printf("eror with pokemon txt");
        return;
    }

    char line[200];
    int pokemonindex = 0;

    while (fgets(line, sizeof(line), file) && pokemonindex < MAX_POKEMONS)
    {
        char name[50];
        char type1name[50];
        char type2name[50];
        int maxHP, attack, defense, spAtk, spDef, speed;

       
        int control = sscanf(line, "%s %s %s %d %d %d %d %d %d", name, type1name, type2name, &maxHP, &attack, &defense, &spAtk, &spDef, &speed);

        if (control < 9)
        {
            continue; 
        }

        // pokemonstruct
        strcpy(pokemons[pokemonindex].name, name);

        // first type
        int type1index = findTypeIndex(types, type1name);
        if (type1index >= 0)
        {
            pokemons[pokemonindex].types[0] = types[type1index];
        }
        else
        {
            // if type not found take first one
            pokemons[pokemonindex].types[0] = types[0];
        }
        // second type have or not 
        if (strcmp(type2name, "-") == 0)
        {
            // use none(18. index)
            pokemons[pokemonindex].types[1] = types[MAX_TYPES]; 
        }
        else
        {
           // if this has
            int type2index = findTypeIndex(types, type2name);
            if (type2index >= 0)
            {
                pokemons[pokemonindex].types[1] = types[type2index];
            }
            else
            {
                // if not have type use none
                pokemons[pokemonindex].types[1] = types[MAX_TYPES];
            }
        }

       
        pokemons[pokemonindex].maxHP = maxHP;
        pokemons[pokemonindex].currentHP = maxHP; 
        pokemons[pokemonindex].attack = attack;
        pokemons[pokemonindex].defense = defense;
        pokemons[pokemonindex].spAtk = spAtk;
        pokemons[pokemonindex].spDef = spDef;
        pokemons[pokemonindex].speed = speed;

        //randomly take 4 moves
        int usedmovesindx[MAX_MOVES] = {0};
        for (int i = 0; i < MAX_MOVES_PER_POKEMON; i++)
        {
            int randommoveindex;

            randommoveindex = rand() % MAX_MOVES;
            do
            {
                randommoveindex = rand() % MAX_MOVES;
            } while (usedmovesindx[randommoveindex]);

            pokemons[pokemonindex].moves[i] = moves[randommoveindex];
            usedmovesindx[randommoveindex] = 1;
        }

        pokemonindex++;
    }

    fclose(file);
}
// find type index
int findTypeIndex(Type *types, char *typename)
{
    for (int i = 0; i < MAX_TYPES; i++)
    {
        if (strcmp(types[i].name, typename) == 0)
        {
            return i;
        }
    }
    return -1; 
}
//find move index
int findMoveIndex(Move *moves, char *movename)
{
    for (int i = 0; i < MAX_MOVES; i++)
    {
        if (strcmp(moves[i].name, movename) == 0)
        {
            return i;
        }
    }
    return -1; 
}

