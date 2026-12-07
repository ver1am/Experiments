#include "stdio.h"
#include "Engine.c"
#include "NN.c"

char board[8][8]   = {};
char board_p[8][8] = {};

int main() {
    // next = time(NULL);

    // playtest();

    // fevolution();

    // printf("sloy:%d | weight:%2.2f | num:%d | newweight:%2.2f\n",sloy,weight,num,sloy == 1 ? weights_layer1[num/25][num%16] : weights_layer2[num/16][num%25]);
    // // printf("%f\n",weights_layer2[num/16][num % 25]);

    // bevolution();

    // printf("sloy:%d | weight:%2.2f | num:%d | newweight:%2.2f\n",sloy,weight,num,sloy == 1 ? weights_layer1[num/25][num%16] : weights_layer2[num/16][num%25]);

    initw();

    for (int i = 0;i<5000;i++) {
        playtest();
    }

    // fillboard(8,8,board,10);

    // seeallempties(7,8,8,board,board_p);

    // for (char j = 0;j<8;j++) {
    //     for (char i = 0;i<8;i++) {
    //         printf("%2d ",board[j][i]);
    //     }
    //     printf("\n");
    // }

    // printf("Player:\n");
    // for (char j = 0;j<8;j++) {
    //     for (char i = 0;i<8;i++) {
    //         printf("%2d ",board_p[j][i]);
    //     }
    //     printf("\n");
    // }

    // for (char i = 0; i < 25; i++) {
    //     inputs[i] = dataset[0][i/5][i%5];
    //     printf("input:%d %2.2f\n",i,inputs[i]);
    // }

    // BACKPROP

    // initw();

    // for (int i = 0;i<50000;i++) {
    //     float error = 0;
    //     for (char j = 0;j<3;j++) {
    //         loaddataset(j);

    //         clears();

    //         forward();

    //         error += backprop(0);
    //     }
    //     if (i%100 == 0) printf("EPOCH:%d | LOSS:%f\n",i,error);
    // }

    // showtest(0);

}