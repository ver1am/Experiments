#include "stdio.h"

char inputs[9]    = {};
char neurons[9]   = {};
char outputs[9]   = {};
char weights_layer1[81] = { // Я сам посидел и придумал такие веса для интереса
    1,0,0, 1,0,0, 1,0,0, // Левый столб
    0,1,0, 0,1,0, 0,1,0, // Середина
    0,0,1, 0,0,1, 0,0,1, // Правый
    1,1,1, 0,0,0, 0,0,0, // Первый ряд
    0,0,0, 1,1,1, 0,0,0, // Второй
    0,0,0, 0,0,0, 1,1,1, // Третий
    1,0,0, 0,1,0, 0,0,1, // Диагональ слева сверху справа вниз
    0,0,1, 0,1,0, 1,0,0, // Слева внизу справа вверх
    0,0,0, 0,0,0, 0,0,0,
};

char weights_layer2[81] = {};

char board[3][3] = {};

bool checkWin(char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }

    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1;

    return 0;
}

char activation(char x)  {
    if (x < 0) return 0;
    return x;
}

void forward(char*weights2) {
    for (char i = 0; i < 9; i++) {
        neurons[i] = 0;
        outputs[i] = 0;
    }

    for (char i = 0;i<9;i++) {
        for (char j = 0;j<9;j++) {
            neurons[i] += inputs[j] * weights_layer1[(i*9)+j];
        }
        neurons[i] = activation(neurons[i]);
    }
    // Output
    for (char i = 0;i<9;i++) {
        for (char j = 0;j<9;j++) {
            outputs[i] += neurons[j] * weights2[(i*9)+j];
        }
    }
}

char maxM(char* M) {
    char max_val = -128;
    char max_idx = -1;

    for (char i = 0; i < 9; i++) {
        if (board[i / 3][i % 3] != 0) continue;
        if (M[i] > max_val) {
            max_val = M[i];
            max_idx = i;
        }
    }

    if (max_idx == -1) {
        for (char i = 0; i < 9; i++) {
            if (board[i / 3][i % 3] == 0) return i;
        }
    }

    return max_idx;
}

void boardtoinputs() {
    for (char i = 0;i<9;i++) inputs[i] = board[i/3][i%3];
}

// 1  X
// 0  Draw
// -1 O
// -2 Bad move
char play(char* wX, char* wO) {
    char moves = 0;
    
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            board[r][c] = 0;
        }
    }

    while (true) {
        // First Move always for X
        boardtoinputs();
        forward(wX);
        moves++;
        char chislo = maxM(outputs);
        if (board[chislo/3][chislo%3] != 0) return -2;
        board[chislo/3][chislo%3] = 1;
        if (moves == 9) return 0;
        if (checkWin(1)) return 1;

        boardtoinputs();
        forward(wO);
        moves++;
        chislo = maxM(outputs);
        if (board[chislo/3][chislo%3] != 0) return -2;
        board[chislo/3][chislo%3] = -1;
        if (moves == 9) return 0;
        if (checkWin(-1)) return -1;
    }
}

unsigned long int next = 2;
int rand() {
    next = next * 1103515245 + 12345;
    return (unsigned int)(next / 65536) % 32768;
}

void randomwA(char* weights) {
    for (char i = 0; i < 81; i++) {
        weights[i] = (rand() % 3) - 1;
    }
}

char opponent[81] = {};

char lastweights[81] = {};

void randomwO(char* weights) {
    weights[rand()%81] = (rand() % 3) - 1;
}

// a to
void settoset(char* a,char* b) {
    for (char i = 0;i<81;i++) {
        a[i] = b[i];
    }
}

int main() {
    // forward(weights_layer2);

    randomwA(opponent);
    randomwA(weights_layer2);

    // for (char i = 0;i<81;i++) {
    //     printf("%d",opponent[i]);
    //     if (i % 9 == 0) printf("\n");
    // }

    settoset(lastweights, weights_layer2); 

    int best_tournament_score = -9999;

    for (int i = 0; i < 5000; i++) {
        settoset(weights_layer2, lastweights);
        randomwO(weights_layer2); 

        int current_tournament_score = 0;

        for (int m = 0; m < 20; m++) {
            randomwA(opponent);
            char match = play(weights_layer2, opponent);
            
            if (match == 1)  current_tournament_score += 3;
            if (match == 0)  current_tournament_score += 1;
            if (match == -1) current_tournament_score -= 5;
        }

        if (current_tournament_score >= best_tournament_score) {
            settoset(lastweights, weights_layer2);
            best_tournament_score = current_tournament_score;
        }

        if (i % 250 == 0 || i == 4999) {
            randomwA(opponent);
            printf("Epoch:%d | Тестовый матч лучшей сети:%d | Очки лидера в турнире: %d (max: %d)\n", 
                   i, play(lastweights, opponent), best_tournament_score, 20 * 3);
        }
    }

    // for (char i = 0;i<9;i++) {
    //     printf("%d %d %d\n",inputs[i],neurons[i],outputs[i]);
    // }

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == 1)  printf(" X ");
            if (board[r][c] == 0)  printf(" . ");
            if (board[r][c] == -1) printf(" O ");
        }
        printf("\n");
    }
}