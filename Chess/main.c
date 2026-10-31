#include "stdio.h"
#include "Engine.c"

typedef unsigned char byte;

int state = 42; 

int rand(void) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

void boardprint() {
    for (byte y = 0; y < 8;y++) {
        for (byte x = 0; x < 8;x++) {
            printf("%c ",board[y*8+x]);
        }
        printf("\n");
    }
}

char playermove[20];
short ppos   = -1;
char frompos = 0;
char topos   = 0;
int main() {
    setfigure('p',13);
    // setfigure('b',22);
    boardprint();

    // printf("Pos: %u\n",getposl("h8"));
    // printf("Pos: %c\n",getfigure(24));
    // printf("Pos: %c\n",getfigure(26));
    // printf("Move p: %x\n",canmovefigure(8,24));
    printf("Check K: %d\n",checkforking(13));

    // while (true) {
    //     scanf("%s",playermove);

    //     ppos    = getposL(playermove);
    //     frompos = ppos & 0xFF;
    //     topos   = ppos >> 8;
    //     if (frompos == -1 || topos == -1) {
    //         printf("Bad move player. Try again\n");
    //         continue;
    //     }

    //     printf("Player move:%s , frompos:%d , topos:%d\n",playermove,frompos,topos);
    //     if (!canmovefigure(frompos,topos)) {
    //         printf("Bad move player. Try again\n");
    //         continue;
    //     }
    //     movefigure(frompos,topos);

    //     // BOT
    //     state += ppos;
    //     while (true) {
    //         char botposfrom = rand() & 0b00111111;
    //         if (getteam(board[botposfrom]) != -1) continue;
    //         char botposto   = rand() & 0b00111111;
    //         if (getteam(board[botposto]) == -1) continue;
    //         printf("Bot attempt:, frompos:%d , topos:%d\n",botposfrom,botposto);
    //         if (canmovefigure(botposfrom,botposto)) {
    //             printf("Bot move:, frompos:%d , topos:%d\n",botposfrom,botposto);
    //             movefigure(botposfrom,botposto);
    //             break;
    //         }
    //     }
    //     boardprint();
    // }
}