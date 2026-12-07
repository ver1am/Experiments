#include <math.h>
#include <stdio.h>

typedef unsigned int IC_T;
typedef unsigned int MANPOWER_T;
typedef int ID_T;

#define POLKSMAX  5
#define INPOLKMAX 4

typedef enum {
    FOREST,
    STEPPE,
    GRASSLAND,
    SAVANNA,
    DESERT,
    SEMIDESERT,
    TUNDRA,
    SWAMP,
    ICESHEET,
    MOUNTAINS,
    HILLS,
    PLAIN,
    BEACH,
    WATER,
} TERRAIN_T;

typedef struct {
    unsigned short attack;
    unsigned short piercing;    // / 10

    unsigned short armor;       // / 10
    unsigned short defense;
    unsigned short breakthrough;

    unsigned short speed;       // / 10

    short adaptability; // / 10 , may be from -1000 to 1000 , for temperatures

    MANPOWER_T manpower;
    IC_T ic;
} BATTALION_T;

typedef struct {
    BATTALION_T* bat_template;

    short organization; // Organization and strength / 10. if organization == 0, the division is out of the fight
    short strength; // Battalion supply level / 10
} BATTALION_W;

typedef struct {
    const char* full_name;

    void* commands; // If +0 offset == COMMANDER_T then commands
} COMMANDER_T;

typedef struct {
    COMMANDER_T* comm;
    ID_T countryid;

    ID_T cell_id; // Pos

    BATTALION_W polks[POLKSMAX][INPOLKMAX]; // includes supp polk but that’s the player’s decision. REMINDER!! Values IN DIVISION not created struct
} DIVISION_T;

DIVISION_T divisions[];

typedef struct {
    ID_T countryid;
    TERRAIN_T   terrain;

    ID_T cell_id;

    float temperature; // Celcia
} CELL_T;

typedef struct {
    bool defending; // Zero if batally attacking, One batenemy shooting batally breakthrough
} sortbat_cfg;

void sortbat(BATTALION_W* batally,BATTALION_W* batenemy,BATTALION_W** target,sortbat_cfg CFG) {
    if (batenemy->bat_template == 0) return;

    // printf("%p\n", (void *)batenemy->bat_template);
    // printf("%d\n", batenemy->strength);

    {
        // Armor
        unsigned short calc = batenemy->bat_template->armor / (1000 / batenemy->strength);
        printf("calc = %d\n",calc);

        if (batally->bat_template->piercing > calc) {
            if (*target == 0) {
                *target = batenemy;
                return;
            }

            if (calc > (*target)->bat_template->armor / (1000 / (*target)->strength)) {
                *target = batenemy;
            }
        }
    }

    // Последний код 15 летия
    // TODO Сортировка по урону для лучшего импакта
    if (CFG.defending == 0) {
        if (batally->bat_template->attack > batenemy->bat_template->defense) {
            if (*target != 0 && batenemy->bat_template->defense > (*target)->bat_template->defense) *target = batenemy;
        }
    } else {
        
    }
}

// TODO Сделать ответку по breakthrough 
void divisionbattle(DIVISION_T* attacking, DIVISION_T* defending) {
    for (char i = 0; i < POLKSMAX*INPOLKMAX; i++) {
        BATTALION_W* batally = &attacking->polks[i/INPOLKMAX][i%INPOLKMAX];

        if (batally->bat_template == 0 ||
            batally->strength     == 0 ||
            batally->organization == 0) continue;

        BATTALION_W* target = 0;

        for (char j = 0; j < POLKSMAX*INPOLKMAX; j++) {
            BATTALION_W* batenemy = &defending->polks[j/INPOLKMAX][j%INPOLKMAX];

            sortbat(batally,batenemy,&target);
        }

        if (target == 0) continue;

        short dmg = batally->bat_template->attack - target->bat_template->defense;
        
        if (dmg <= 0) continue;

        target->organization -= dmg;
        target->strength     -= dmg/2;
    }

    // Defending
    for (char i = 0; i < POLKSMAX*INPOLKMAX; i++) {
        BATTALION_W* defbat = &defending->polks[i/INPOLKMAX][i%INPOLKMAX];

        if (defbat->bat_template == 0 ||
            defbat->strength     == 0 ||
            defbat->organization == 0) continue;

        BATTALION_W* target = 0;

        for (char j = 0; j < POLKSMAX*INPOLKMAX; j++) {
            BATTALION_W* batenemy = &attacking->polks[j/INPOLKMAX][j%INPOLKMAX];

            sortbat(batally,batenemy,&target);
        }

        if (target == 0) continue;

        short dmg = batally->bat_template->attack - target->bat_template->defense;
        
        if (dmg <= 0) continue;

        target->organization -= dmg;
        target->strength     -= dmg/2;
    }
}

// ALLY ENEMY must end with -1!
// ALLY is attacking
// ENEMY is defending
void battle_tick(ID_T ALLY[],ID_T ENEMY[]) {
    // Sizes
    unsigned short ally_divs  = 0;
    unsigned short enemy_divs = 0;

    for (; ALLY[ally_divs] != -1; ally_divs++);
    for (; ENEMY[enemy_divs] != -1; enemy_divs++);

    float sot                      = (float)ally_divs / enemy_divs;
    unsigned short allysot         = lroundf(sot);
    float sotreverse               = 1.0f / sot;
    unsigned short allysotreverse  = lroundf(sotreverse);

    unsigned short enemy_divI = 0;
    for (unsigned short ally_divI  = 0; ally_divI < ally_divs;ally_divI++) {
        if (sot < 1.0f) {
            char error = allysotreverse;
            if (ally_divI == ally_divs-1) {
                error = enemy_divs - enemy_divI;
            }

            for (unsigned short offset = 0;offset < error;offset++) {
                printf("Offset = %d | Global = %d | Result = %d | debug = %d\n",offset,enemy_divI,enemy_divI+offset,allysotreverse);
                divisionbattle(&divisions[ALLY[ally_divI]],&divisions[ENEMY[enemy_divI+offset]]);
            }
            enemy_divI += allysotreverse;
        } else {
            char raz = 1;

            if (ally_divI % allysot == 0 && ally_divI != 0) enemy_divI++;

            if (enemy_divI == enemy_divs-1) {
                raz = ally_divs - ally_divI;
            }

            for (char i = 0; i < raz;i++) {
                printf("Attacking = %d | Enemy = %d | debug = %d\n",ally_divI,enemy_divI,raz);
                divisionbattle(&divisions[ALLY[ally_divI]],&divisions[ENEMY[enemy_divI]]);
                if (raz != 1) ally_divI++;
            }
        }
    }
}