#include "defines.h"

CELL_T board[8][8] = {};

ID_T ally[] = {0,-1};
ID_T enemy[] = {1,-1};

BATTALION_T template = {
    .piercing = 60,
    .attack   = 300,
};

BATTALION_T entemplate = {
    .armor    = 50, // / 10
    .defense  = 200,
};

DIVISION_T divisions[2] = {
    {
        .polks[0][0] = {
            .bat_template = &template,
            .strength = 1000,
            .organization = 1000,
        },
        .polks[0][1] = {
            .bat_template = &template,
            .strength = 1000,
            .organization = 1000,
        }
    },

    {
        .polks[0][0] = {
            .bat_template = &entemplate,
            .strength = 1000,
            .organization = 1000,
        }
    },

};

int main() {
    
    // divisionbattle(&allydiv,&endiv);
    battle_tick(ally,enemy);

    printf("%d\n",divisions[1].polks[0][0].organization);
    printf("%d\n",divisions[1].polks[0][0].strength);
    // printf("%p\n",&enbat);
}