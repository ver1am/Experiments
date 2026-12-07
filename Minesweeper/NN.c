#include "stdio.h"
#include "Engine.h"

// Нужен будет биас

char dataset[][5][5] = {
    {0, 0, 0, 0, 0,
     0, 0, 0, 0, 0,
     0, 0, 0, 0, 0,
     0, 0, 0, 0, 1,
     0, 0, 0, 1, 1},

    {0, 0, 0, 0, 0,
     0, 0, 0, 1, 2,
     0, 0, 0, 1, 1,
     0, 0, 0, 1, 0,
     0, 0, 0, 1, 1},

    {3, 0, 0, 0, 0,
     0, 0, 0, 0, 0,
     0, 0, 0, 2, 0,
     0, 1, 0, 3, 0,
     0, 0, 0, 2, 1},
};

char dataset_right[][5][5] = {
    {0, 0, 0, 0, 0,
     0, 0, 0, 0, 0,
     0, 0, 0, 1, 1,
     0, 0, 1, -1,0,
     0, 0, 1, 0, 0},

    {0, 0, 1, -1, -1,
     0, 0, 1, 0, 0,
     0, 0, 1, 0, 0,
     0, 0, 1, 0, -1,
     0, 0, 1, 0, 0},

    {0, -1, 0, 0, 0,
     -1, -1, 0, 0, 0,
     1, 1, 1, 0, 0,
     1, 0, 0, 0, -1,
     1, 1, 0, 0, 0}
};

// 25 16 25
float weights_layer1[25][16] = {};
float weights_layer2[16][25] = {};


float inputs[25]  = {}; // Можно в чар но боюсь за баг в вычислениях
float neuronsnorelu[16] = {}; // Для градиентов
float neuronsrelu[16] = {};
float outputs[25] = {};

void initw() {
    for (char i = 0;i<25;i++) {
        for (char j = 0;j<16;j++) {
            weights_layer1[i][j] = ((float)rand() / 32768.0f) - 0.5f;
            weights_layer2[j][i] = ((float)rand() / 32768.0f) - 0.5f;
        }
    }
}

void loaddataset(char x) {
    for (char i = 0;i<25;i++) {
        inputs[i] = dataset[x][i/5][i%5];
    }
}

void clears() {
    for (char i = 0;i<25;i++) {
        // inputs[i] = 0.0f;
        outputs[i] = 0.0f;
    }
    for (char i = 0;i<16;i++) {
        neuronsnorelu[i] = 0.0f;
        neuronsrelu[i] = 0.0f;
    }
}

float activation(float x) {
    return x < 0 ? 0 : x;
}

float activationp(float x) {
    return x < 0 ? 0 : 1;
}

void forward() {
    // Занулять нужно

    for (char i = 0;i<16;i++) {
        for (char j = 0;j<25;j++) {
            neuronsnorelu[i] += weights_layer1[j][i] * inputs[j];
        }
        neuronsrelu[i] = activation(neuronsnorelu[i]);
    }

    for (char i = 0;i<25;i++) {
        for (char j = 0;j<16;j++) {
            outputs[i] += weights_layer2[j][i] * neuronsrelu[j];
        }
    }
}

float lr = 0.0001;

float error_hidden[16] = {};
float backprop(char x) {
    float returnerror = 0;

    float error_out = 0;
    float grad      = 0;

    for (char j = 0; j < 16; j++) {
        error_hidden[j] = 0.0f;
    }

    for (char i = 0;i<25;i++) {
        error_out = dataset_right[x][i/5][i%5]-outputs[i];

        for (char j = 0;j<16;j++) {
            error_hidden[j] += (error_out * weights_layer2[j][i]) * activationp(neuronsnorelu[j]);

            grad = error_out * neuronsrelu[j];

            weights_layer2[j][i] += lr * grad;
        }
        returnerror += error_out;
    }

    for (char i = 0;i<16;i++) {
        for (char j = 0;j<25;j++) {
            grad = error_hidden[i] * inputs[j];
            weights_layer1[j][i] += lr * grad;
        }
    }

    return returnerror;
}

char maxM(float a[],char size) {
    char idx = -127;
    float num = 0;

    for (int i = 0;i<size;i++) {
        if (a[i] >= num) {
            num = a[i];
            idx = i;
        }
    }

    return idx;
}

char playtest() {
    char board[5][5]   = {};
    char board_p[5][5] = {};

    clears();

    fillboard_pos(rand()%64,5,5,board,board_p,5);

    while (1) {
        for (char i = 0;i<25;i++) {
            inputs[i] = board_p[i/5][i%5];
        }

        forward();
        
        char idx = maxM(outputs,25);
        // for (char i = 0;i<25;i++) {
        //     printf("%d ",outputs[i]);
        // }

        // printf("%d | %d\n",idx,board[idx/5][idx%5]);

        char move = checkmove(idx,5,5,board,board_p);

        if (move == -1) return -1;
        else if (move == 0) return 0;

        board_p[idx/5][idx%5] = board[idx/5][idx%5];
        seeallempties(idx,5,5,board,board_p);

        // print_board(5,5,board);
        // printf("P\n");
        // print_board(5,5,board_p);

        bool end = true;
        for (char i = 0;i<25;i++) {
            if (board_p[i/5][i%5] == 0) {
                end = false;
                break;
            }
        }
        if (end) return 1;
    }
}


char sloy = -1;
float weight = 0;
short num = 0;

void fevolution() {
    sloy = rand() & 1;
    num = rand() % 400;
    if (sloy == 1) {
        weight = weights_layer1[num/25][num % 16];

        weights_layer1[num/25][num % 16] = (float)rand() / 32768.0f;
    } else {
        weight = weights_layer1[num/16][num % 25];

        weights_layer2[num/16][num % 25] = (float)rand() / 32768.0f;
    }
}

void bevolution() {
    if (sloy == 1) {
        weights_layer1[num/25][num % 16] = weight;
    } else {
        weights_layer2[num/16][num % 25] = weight;
    }
}

void showtest(char x) {
    loaddataset(x);

    forward();

    for (char i = 0;i<25;i++) {
        if (i%5 == 0) printf("\n");
        printf("%2.2f ",outputs[i]);
    }
}