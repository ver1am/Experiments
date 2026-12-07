#include "Engine.h"
unsigned long int next = 5;
int rand() {
    next = next * 1103515245 + 12345;
    return (unsigned int)(next / 65536) % 32768;
}

void print_board(char width,char height,char board[height][width]) {
    for (char j = 0;j<height;j++) {
        for (char i = 0;i<width;i++) {
            printf("%2d ",board[j][i]);
        }
        printf("\n");
    }
}

// -1 on board MINE
// 0 Empty
// 1-9 Numbers
void fillboard(char width, char height, char board[height][width],
                char mines) 
{
    int size = width * height;
    // Mines
    while (mines) {
        for (int i = 0; i < size; i++) {
            if (mines == 0) break;
            if (board[i / width][i % width] == -1) continue;
            char slot = rand() & 7; // You can change for any full bits mask like 3 7 15
            board[i/width][i%width] = slot == 1 ? -1 : 0; 
            mines -= slot == 1;
        }
    }
    // Numbers
    for (int i = 0; i < size; i++) {
        char w = i % width;
        char h = i / width;
        if (board[h][w] == -1) continue;

        char nearmines = 0;
        for (char y = -1;y<=1;y++) {
            for (char x = -1;x<=1;x++) {
                char newy = h+y;
                char newx = w+x;

                if (newy >= 0 && newx >= 0 && newy < height && newx < width) {
                    if (x == 0 && y == 0) continue;
                    if (board[newy][newx] == -1) {
                        nearmines++;
                    }
                }
            }
        }
        board[h][w] = nearmines;
    }
}

// board_player is:
// -2  Empty
// -1  Flag
// 0   Fog of war
// 1-9 Number
// Returns:
// 0  Exploded
// 1  Gucci
// -1 Bad move
char checkmove(char pos,char width,char height,char board[height][width],char board_player[height][width]) {
    if (pos>width*height && 0>width*height) return -1;

    char y = pos / width;
    char x = pos % width;

    if (board_player[y][x] != 0) return -1;

    if (board[y][x] == -1) return 0;
    return 1;
}

void seeallempties(char pos,char width,char height,char board[height][width],char board_player[height][width]) {
    // printf("NEW:pos %d\n",pos);
    char w = pos % width;
    char h = pos / width;

    if (board[h][w] != 0) return;

    for (char y = -1;y<=1;y++) {
        for (char x = -1;x<=1;x++) {
            char newy = h+y;
            char newx = w+x;

            if (newy >= 0 && newx >= 0 && newy < height && newx < width) {
                // printf("newy:%d newx:%d\n",newy,newx);
                if (x == 0 && y == 0) continue;
                if (board_player[newy][newx] == -2) continue;
                if (board[newy][newx] == 0) {
                    board_player[newy][newx] = -2;
                    seeallempties(newy*height+newx,width,height,board,board_player);
                } else if (board[newy][newx] >= 1) {
                    board_player[newy][newx] = board[newy][newx];
                }
            }
        }
    }
}


void fillboard_pos(char pos,char width, char height, char board[height][width],char board_p[height][width],char mines) {
    fillboard(width,height,board,mines);

    while (1) {
        if (board[pos/height][pos%width] != -1) break;
        fillboard(width,height,board,mines);
    }

    if (board[pos/height][pos%width] == 0) {
        seeallempties(pos,width,height,board,board_p);
    } else {
        board_p[pos/height][pos%width] = board[pos/height][pos%width];
    }
}