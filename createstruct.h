#ifndef CREATESTRUCT_H
#define CREATESTRUCT_H
#define MAX_TYPES 18 
#define MAX_POKEMONS_PER_PLAYER 6
#define MAX_MOVES_PER_POKEMON 4
#define MAX_TYPES_PER_POKEMON 2
#define MAX_NAME_LENGTH 50

typedef enum
{
   PHYSICAL, // Fiziksel saldırı
   SPECIAL   // Özel saldırı
} MoveCategory;

typedef struct
{
   char atkName[MAX_NAME_LENGTH]; // Saldıran tipin adı
   char defName[MAX_NAME_LENGTH]; // Savunan tipin adı
   double multiplier;             // Hasar çarpanı (0, 0.5, 1, 2)
} TypeEffect;

typedef struct
{
   char name[MAX_NAME_LENGTH];    // Tip adı (Normal, Fire, Water, vb.)
   TypeEffect effects[MAX_TYPES]; // Bu tipin diğer tiplere karşı etkileri
} Type;

typedef struct
{
   char name[MAX_NAME_LENGTH]; // Hareket adı
   Type type;                  // Hareketin tipi
   MoveCategory category;      // Hareket kategorisi (Fiziksel/Özel)
   double power;               // Hareketin gücü
} Move;

typedef struct
{
   char name[MAX_NAME_LENGTH];        // Pokemon adı
   Type types[MAX_TYPES_PER_POKEMON]; // Pokemon'un tipleri (1 veya 2 tip)
   int maxHP;                         // Maksimum can puanı
   int currentHP;                     // Mevcut can puanı
   int attack;                        // Saldırı gücü (fiziksel saldırılar için)
   int defense;                       // Savunma gücü (fiziksel saldırılara karşı)
   int spAtk;                         // Özel saldırı gücü (özel saldırılar için)
   int spDef;                         // Özel savunma gücü (özel saldırılara karşı)
   int speed;                         // Hız (kimin önce saldıracağını belirler)
   Move moves[MAX_MOVES_PER_POKEMON]; // Pokemon'un sahip olduğu hareketler (4 adet)
} Pokemon;

typedef struct
{
   char name[MAX_NAME_LENGTH];                // Oyuncu adı
   Pokemon Pokemons[MAX_POKEMONS_PER_PLAYER]; // Oyuncunun Pokemon takımı (6 adet)
   int currentIndex;                          // Şu anki aktif Pokemon'un indeksi
} Player;

#endif