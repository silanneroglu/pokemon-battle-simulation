#include <stdio.h>
#include "createfunctions.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
void applyDamage(Player *at, Player *def, int atMovindx, int defMovindx, int atAct, int defAct)
{
    Pokemon *atpok = &at->Pokemons[at->currentIndex];
    Pokemon *defpok = &def->Pokemons[def->currentIndex];

    // Speed control - who will strike first?
    int atfirst;
    if (atpok->speed >= defpok->speed)
    {
        atfirst = 1;
        printf("%s is faster than %s\n", atpok->name, defpok->name);
    }
    else
    {
        atfirst = 0;
        printf("%s is faster than %s\n", defpok->name, atpok->name);
    }
    // Pokemon changelog cannot attack 
    if (atAct == 2)
        atMovindx = -1;
    if (defAct == 2)
        defMovindx = -1;

    // The first attack (the faster one)
    if (atfirst == 1 && atMovindx >= 0)
    {
        AttackFunction(at, def, atMovindx);
    }
    else if (!atfirst && defMovindx >= 0)
    {
        AttackFunction(def, at, defMovindx);
    }

    // Second attack (the slower one, if the first one didn't knock them out)
    if (!atfirst && atMovindx >= 0 && atpok->currentHP > 0)
    {
        // Atacker is attacking
        AttackFunction(at, def, atMovindx);
    }
    else if (atfirst && defMovindx >= 0 && defpok->currentHP > 0)
    {
        // The defender is attacking
        AttackFunction(def, at, defMovindx);
    }
}
// Returns the effectiveness of a move type against a Pokemon type
double getTypeEffect(Type moveType, Type pokemonType)
{
    // find the multiplier
    for (int i = 0; i < MAX_TYPES; i++)
    {
        if (strcmp(moveType.effects[i].defName, pokemonType.name) == 0)
        {
            return moveType.effects[i].multiplier;
        }
    }
    // If it is None, return 1.0
    if (strcmp(pokemonType.name, "None") == 0)
    {
        return 1.0;
    }
    return 1.0; // Bulunamazsa varsayılan olarak 1.0
}
//applying attack
void AttackFunction(Player *at, Player *def, int moveindx)
{
    Pokemon *attackerPokemon = &at->Pokemons[at->currentIndex];
    Pokemon *defenderPokemon = &def->Pokemons[def->currentIndex];

    Move move = attackerPokemon->moves[moveindx];
    double damage = move.power;

    int atstat, defstat;

    if (move.category == PHYSICAL)
    {
        atstat = attackerPokemon->attack;
        defstat = defenderPokemon->defense;
    }
    else
    {
        atstat = attackerPokemon->spAtk;
        defstat = defenderPokemon->spDef;
    }

    damage = damage * ((double)atstat / defstat);

    // calculate type effects
    double typeEffect1 = getTypeEffect(move.type, defenderPokemon->types[0]);
    double typeEffect2 = getTypeEffect(move.type, defenderPokemon->types[1]);
    damage = damage * typeEffect1 * typeEffect2;

    // stab control
    double stab = 1.0;
    if (strcmp(move.type.name, attackerPokemon->types[0].name) == 0 || strcmp(move.type.name, attackerPokemon->types[1].name) == 0)
    {
        stab = 1.5;
    }
    damage = damage * stab;

    // apply the damage
    defenderPokemon->currentHP -= (int)damage;
    if (defenderPokemon->currentHP < 0)
    {
        defenderPokemon->currentHP = 0;
    }
    printf("\n%s %d damages to %s\n", attackerPokemon->name, (int)damage, defenderPokemon->name);
    printf("Remaining HP of %s: %d\n", defenderPokemon->name, defenderPokemon->currentHP);

    if (defenderPokemon->currentHP == 0)
    {
        printf("%s has fainted!\n", defenderPokemon->name);
        // switch to the next live pokemon
        int nextIndex = -1;
        for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
        {
            if (def->Pokemons[i].currentHP > 0)
            {
                nextIndex = i;
                break;
            }
        }
        if (nextIndex >= 0)
        {
            def->currentIndex = nextIndex;
            printf("%s took %s out to fight!\n", def->name, def->Pokemons[nextIndex].name);
        }
    }
}



/*#include <stdio.h>
#include "createfunctions.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

void applyDamage(Player *attacker, Player *defender, int attackerMoveIndex, int defenderMoveIndex, int attackerAction, int defenderAction)

{
    Pokemon *attackerPokemon = &attacker->Pokemons[attacker->currentIndex];
    Pokemon *defenderPokemon = &defender->Pokemons[defender->currentIndex];

    // Hız kontrolü - kim önce saldıracak?
    int attackerFirst = (attackerPokemon->speed >= defenderPokemon->speed) ? 1 : 0;
    if (attackerFirst == 1)
    {
        printf("\n%s, hızı  %s'e göre daha fazla \n", attackerPokemon->name, defenderPokemon->name);
    }
    else
    {
        printf("\n%s, hızı  %s'e göre daha fazla \n", defenderPokemon->name, attackerPokemon->name);
    }
    // Eğer oyuncu Pokemon değiştirdiyse saldıramaz
    if (attackerAction == 2)
    {
        attackerMoveIndex = -1;
    }
    if (defenderAction == 2)
    {
        defenderMoveIndex = -1;
    }

    // İlk saldırı (daha hızlı olan)
    if (attackerFirst && attackerMoveIndex >= 0)
    {
        // Attacker saldırıyor
        Move move = attackerPokemon->moves[attackerMoveIndex];
        double damage = move.power;

        // Attack/Defense hesapla
        int attackStat, defenseStat;
        if (move.category == PHYSICAL)
        {
            attackStat = attackerPokemon->attack;
            defenseStat = defenderPokemon->defense;
        }
        else
        {
            attackStat = attackerPokemon->spAtk;
            defenseStat = defenderPokemon->spDef;
        }

        damage = damage * ((double)attackStat / defenseStat);

        // Tip etkilerini hesapla
        double typeEffect1 = getTypeEffectiveness(move.type, defenderPokemon->types[0]);
        double typeEffect2 = getTypeEffectiveness(move.type, defenderPokemon->types[1]);
        damage = damage * typeEffect1 * typeEffect2;

        // STAB (Same-Type Attack Bonus) kontrolü
        double STAB = 1.0;
        if (strcmp(move.type.name, attackerPokemon->types[0].name) == 0 ||
            strcmp(move.type.name, attackerPokemon->types[1].name) == 0)
        {
            STAB = 1.5;
        }
        damage = damage * STAB;

        // Hasarı uygula
        defenderPokemon->currentHP -= (int)damage;
        if (defenderPokemon->currentHP < 0)
        {
            defenderPokemon->currentHP = 0;
        }
        printf("\n%s, %s'a %d hasar verdi!\n",
               attackerPokemon->name, defenderPokemon->name, (int)damage);
        printf("%s'in kalan HP'si: %d\n",
               defenderPokemon->name, defenderPokemon->currentHP);

        // Eğer defender bayıldıysa, saldıramaz
        if (defenderPokemon->currentHP <= 0)
        {
            printf("%s bayildi!\n", defenderPokemon->name);
            defenderMoveIndex = -1;

            // Bir sonraki canlı Pokemon'a geç
            int nextIndex = -1;
            for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
            {
                if (defender->Pokemons[i].currentHP > 0)
                {
                    nextIndex = i;
                    break;
                }
            }
            if (nextIndex >= 0)
            {
                defender->currentIndex = nextIndex;
                printf("%s, %s'i cikardi!\n",
                       defender->name, defender->Pokemons[nextIndex].name);
            }
        }
    }
    else if (!attackerFirst && defenderMoveIndex >= 0)
    {
        // Defender saldırıyor (daha hızlı)
        Move move = defenderPokemon->moves[defenderMoveIndex];
        double damage = move.power;

        // Attack/Defense hesapla
        int attackStat, defenseStat;
        if (move.category == PHYSICAL)
        {
            attackStat = defenderPokemon->attack;
            defenseStat = attackerPokemon->defense;
        }
        else
        {
            attackStat = defenderPokemon->spAtk;
            defenseStat = attackerPokemon->spDef;
        }

        damage = damage * ((double)attackStat / defenseStat);

        // Tip etkilerini hesapla
        double typeEffect1 = getTypeEffectiveness(move.type, attackerPokemon->types[0]);
        double typeEffect2 = getTypeEffectiveness(move.type, attackerPokemon->types[1]);
        damage = damage * typeEffect1 * typeEffect2;

        // STAB kontrolü
        double STAB = 1.0;
        if (strcmp(move.type.name, defenderPokemon->types[0].name) == 0 ||
            strcmp(move.type.name, defenderPokemon->types[1].name) == 0)
        {
            STAB = 1.5;
        }
        damage = damage * STAB;

        // Hasarı uygula
        attackerPokemon->currentHP -= (int)damage;
        if (attackerPokemon->currentHP < 0)
        {
            attackerPokemon->currentHP = 0;
        }

        printf("\n%s, %s'a %d hasar verdi!\n",
               defenderPokemon->name, attackerPokemon->name, (int)damage);
        printf("%s'in kalan HP'si: %d\n",
               attackerPokemon->name, attackerPokemon->currentHP);

        // Eğer attacker bayıldıysa, saldıramaz
        if (attackerPokemon->currentHP <= 0)
        {
            printf("%s bayildi!\n", attackerPokemon->name);
            attackerMoveIndex = -1;

            // Bir sonraki canlı Pokemon'a geç
            int nextIndex = -1;
            for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
            {
                if (attacker->Pokemons[i].currentHP > 0)
                {
                    nextIndex = i;
                    break;
                }
            }
            if (nextIndex >= 0)
            {
                attacker->currentIndex = nextIndex;
                printf("%s, %s'i cikardi!\n",
                       attacker->name, attacker->Pokemons[nextIndex].name);
            }
        }
    }

    // İkinci saldırı (daha yavaş olan, eğer bayılmadıysa)
    if (!attackerFirst && attackerMoveIndex >= 0 && attackerPokemon->currentHP > 0)
    {
        // Attacker saldırıyor
        Move move = attackerPokemon->moves[attackerMoveIndex];
        double damage = move.power;

        // Attack/Defense hesapla
        int attackStat, defenseStat;
        if (move.category == PHYSICAL)
        {
            attackStat = attackerPokemon->attack;
            defenseStat = defenderPokemon->defense;
        }
        else
        {
            attackStat = attackerPokemon->spAtk;
            defenseStat = defenderPokemon->spDef;
        }

        damage = damage * ((double)attackStat / defenseStat);

        // Tip etkilerini hesapla
        double typeEffect1 = getTypeEffectiveness(move.type, defenderPokemon->types[0]);
        double typeEffect2 = getTypeEffectiveness(move.type, defenderPokemon->types[1]);
        damage = damage * typeEffect1 * typeEffect2;

        // STAB kontrolü
        double STAB = 1.0;
        if (strcmp(move.type.name, attackerPokemon->types[0].name) == 0 ||
            strcmp(move.type.name, attackerPokemon->types[1].name) == 0)
        {
            STAB = 1.5;
        }
        damage = damage * STAB;

        // Hasarı uygula
        defenderPokemon->currentHP -= (int)damage;
        if (defenderPokemon->currentHP < 0)
        {
            defenderPokemon->currentHP = 0;
        }

        printf("\n%s, %s'a %d hasar verdi!\n",
               attackerPokemon->name, defenderPokemon->name, (int)damage);
        printf("%s'in kalan HP'si: %d\n",
               defenderPokemon->name, defenderPokemon->currentHP);

        // Eğer defender bayıldıysa
        if (defenderPokemon->currentHP <= 0)
        {
            printf("%s bayildi!\n", defenderPokemon->name);

            // Bir sonraki canlı Pokemon'a geç
            int nextIndex = -1;
            for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
            {
                if (defender->Pokemons[i].currentHP > 0)
                {
                    nextIndex = i;
                    break;
                }
            }
            if (nextIndex >= 0)
            {
                defender->currentIndex = nextIndex;
                printf("%s, %s'i cikardi!\n",
                       defender->name, defender->Pokemons[nextIndex].name);
            }
        }
    }
    else if (attackerFirst && defenderMoveIndex >= 0 && defenderPokemon->currentHP > 0)
    {
        // Defender saldırıyor
        Move move = defenderPokemon->moves[defenderMoveIndex];
        double damage = move.power;

        // Attack/Defense hesapla
        int attackStat, defenseStat;
        if (move.category == PHYSICAL)
        {
            attackStat = defenderPokemon->attack;
            defenseStat = attackerPokemon->defense;
        }
        else
        {
            attackStat = defenderPokemon->spAtk;
            defenseStat = attackerPokemon->spDef;
        }

        damage = damage * ((double)attackStat / defenseStat);

        // Tip etkilerini hesapla
        double typeEffect1 = getTypeEffectiveness(move.type, attackerPokemon->types[0]);
        double typeEffect2 = getTypeEffectiveness(move.type, attackerPokemon->types[1]);
        damage = damage * typeEffect1 * typeEffect2;

        // STAB kontrolü
        double STAB = 1.0;
        if (strcmp(move.type.name, defenderPokemon->types[0].name) == 0 ||
            strcmp(move.type.name, defenderPokemon->types[1].name) == 0)
        {
            STAB = 1.5;
        }
        damage = damage * STAB;

        // Hasarı uygula
        attackerPokemon->currentHP -= (int)damage;
        if (attackerPokemon->currentHP < 0)
        {
            attackerPokemon->currentHP = 0;
        }
        printf("\n%s, %s'a %d hasar verdi!\n",
               defenderPokemon->name, attackerPokemon->name, (int)damage);
        printf("%s'in kalan HP'si: %d\n",
               attackerPokemon->name, attackerPokemon->currentHP);

        // Eğer attacker bayıldıysa
        if (attackerPokemon->currentHP <= 0)
        {
            printf("%s bayildi!\n", attackerPokemon->name);

            // Bir sonraki canlı Pokemon'a geç
            int nextIndex = -1;
            for (int i = 0; i < MAX_POKEMONS_PER_PLAYER; i++)
            {
                if (attacker->Pokemons[i].currentHP > 0)
                {
                    nextIndex = i;
                    break;
                }
            }
            if (nextIndex >= 0)
            {
                attacker->currentIndex = nextIndex;
                printf("%s, %s'i cikardi!\n",
                       attacker->name, attacker->Pokemons[nextIndex].name);
            }
        }
    }
}

double getTypeEffectiveness(Type moveType, Type pokemonType)
{
    // TypeEffect dizisinde uygun çarpanı bul
    for (int i = 0; i < MAX_TYPES; i++)
    {
        if (strcmp(moveType.effects[i].defName, pokemonType.name) == 0)
        {
            return moveType.effects[i].multiplier;
        }
    }
    // Eğer None tipi ise, her zaman 1.0 döndür
    if (strcmp(pokemonType.name, "None") == 0)
    {
        return 1.0;
    }
    return 1.0; // Bulunamazsa varsayılan olarak 1.0
}
*/