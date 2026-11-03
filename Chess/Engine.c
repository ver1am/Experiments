#include "stdio.h"

typedef unsigned char byte;

// R - Rook   - Ладья
// N - kNight - Конь
// B - Bishop - Слон
// P - Pawn   - Пешка
// Q - Queen  - Королева
// K - King   - Король
char board[64] = {
    'R','N','B','Q','K','B','N','R',
    'P','P','P','P','P','P','P','P',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    'p','p','p','p','p','p','p','p',
    'r','n','b','q','k','b','n','r',
};
// Я придумал это вместо держания в отдельных местах:
// P - 80  - 01010000
// p - 112 - 01110000
// Иза того что не может быть больше 127 буквы, то первый бит неиспользуемый, 
// я его для хранения того что он ходил буду использовать
// Это нужно для:
// R K P
// Для получения самой фигуры юзай дефайн
#define GETFIGURE(i) ((board[i]) & 0x7F)

bool inverse = false;

char abs(char x) {
    if (x & (1 << 8)) {
        x = ~x + 1;
    }
    return x;
}

char lowletter(char l) {
    if (l < 'a') return l+32;
}

// . 0
// p -1
// P 1
char getteam(char figure) {
    if (figure == '.') return 0;
    if (figure >= 'a') return -1;
    else return 1;
}

/// For UI 
char getfigure(char pos) {
    if (!inverse) {
        return board[pos];
    } else {
        return board[63-pos];
    }
}

char getposl(const char* text) {
    byte X = text[0] - 'a';
    byte Y = text[1] - '1';

    if (X >= 8 || Y >= 8) return -1;

    return (Y * 8) + X;
}

short getposL(const char* text) {
    char frompos = getposl(text);
    char topos   = getposl(&text[2]);

    return frompos | (topos << 8);
}

char posn[3] = {};
char* getposn(char pos) {
    posn[0] = 'a' + pos % 8;
    posn[1] = '1' + pos / 8;
    posn[2] = '\0';

    return posn;
}

void setfigure(char figure,char posn) {
    board[posn] = figure;
}

void movefigure(char frompos,char topos) {
    board[topos] = board[frompos] | 0b10000000;
    board[frompos] = '.';
}

char XY(char X,char Y) { return (Y * 8) + X; }

// -1 Error
// 0 No
// 1 Yes
char checkforking(char pos) {
    char figure = GETFIGURE(pos);
    char team   = getteam(figure);
    figure      = lowletter(figure);

    char x      = pos % 8;
    char y      = pos / 8;

    if (team == '.') return -1;

    if (figure == 'b') {
        for (char i = 0;i<4;i++) { // Сам додумался кст
            char minusx = i % 2 ? 1 : -1;
            char minusy = i / 2 ? 1 : -1;

            // printf("Iteration: %u, minusx: %d, minusy: %d\n",i,minusx,minusy);
            for (char j = 1;pos+XY(j*minusx,j*minusy) < 64;j++) {
                char fig = GETFIGURE(pos+XY(j*minusx,j*minusy));
                if (fig == '.') continue;                                         // If empty
                if (getteam(fig) != team && lowletter(fig) == 'k') return 1;      // If opposite team king
                break;                                                            // If figure but not king 
            }
        }
    }
    if (figure == 'p') {
        char fig = GETFIGURE(pos+XY(-1,team)); // NOTE На последней клетке может уйти за 64
        if (getteam(fig) != team && lowletter(fig) == 'k') return 1;
        fig      = GETFIGURE(pos+XY(1,team));
        if (getteam(fig) != team && lowletter(fig) == 'k') return 1;
    }
    if (figure == 'r') {
        char offset = 0;
        for (char j = 0;j<4;j++) {
            if (j == 0) offset = 1;
            else if (j == 1) offset = -1;
            else if (j == 2) offset = 8;
            else if (j == 3) offset = -8;

            for (
                char i = 0;
                (pos+i) / 8 == pos / 8 || ((j == 2 || j == 3) && (pos+i<64 || pos+i>=0));
                i += offset
            )
            {
                char f = GETFIGURE(pos+i);
                // printf("Offset:%d | Figure:%c | Pos:%d\n",offset,f,pos+i);
                if (f == '.') continue;
                if (getteam(f) != team && lowletter(f) == 'k') return 1;
                if (getteam(f) == team && f == figure) continue;
                break;
            }
        }
    }
    if (figure == 'n') {
        char x = 0;
        char y = 0;

        for (char j = -2;j<=2;j+=4) {
            if (j == 0) x = j; else y = j;

            for (char i = -1;i<=1;i+=2) {
                if (j == 0) y = i; else x = i;

                char xy = XY(x,y);

                if (pos+xy<64 && 0<=pos+xy) {
                    char f = GETFIGURE(pos+xy);
                    // printf("XY:%d | Figure:%c | Pos:%d\n",xy,f,pos+xy);
                    if (f == '.') continue;
                    if (getteam(f) != team && lowletter(f) == 'k') return 1;
                    if (getteam(f) == team && f == figure) continue;
                    break;
                }
            }
        }
    }
    if (figure == 'q') {
        for (char i = 0;i<4;i++) {
            char minusx = i % 2 ? 1 : -1;
            char minusy = i / 2 ? 1 : -1;

            // printf("Iteration: %u, minusx: %d, minusy: %d\n",i,minusx,minusy);
            for (char j = 1;pos+XY(j*minusx,j*minusy) < 64;j++) {
                char fig = GETFIGURE(pos+XY(j*minusx,j*minusy));
                if (fig == '.') continue;                                         // If empty
                if (getteam(fig) != team && lowletter(fig) == 'k') return 1;      // If opposite team king
                break;                                                            // If figure but not king 
            }
        }

        char offset = 0;
        for (char j = 0;j<4;j++) {
            if (j == 0) offset = 1;
            else if (j == 1) offset = -1;
            else if (j == 2) offset = 8;
            else if (j == 3) offset = -8;

            for (
                char i = 0;
                (pos+i) / 8 == pos / 8 || ((j == 2 || j == 3) && (pos+i<64 || pos+i>=0));
                i += offset
            )
            {
                char f = GETFIGURE(pos+i);
                // printf("Offset:%d | Figure:%c | Pos:%d\n",offset,f,pos+i);
                if (f == '.') continue;
                if (getteam(f) != team && lowletter(f) == 'k') return 1;
                if (getteam(f) == team && f == figure) continue;
                break;
            }
        }
    }    
    return 0;
}

typedef struct {
    char frompos;
    char topos;
} MOVE_T;

// Only checking, possible move or not
// For pawns NEEDED lastmove for hit in doublemove
bool canmovefigure(MOVE_T move,MOVE_T lastmove) {
    char frompos   = move.frompos;
    char topos     = move.topos;

    char figure    = GETFIGURE(frompos);
    char tofig     = GETFIGURE(topos);
    char moved     = board[frompos] & 0b10000000;
    char team      = getteam(figure);     // -1 | 1
    char delta     = topos - frompos;
    char delta_abs = abs(delta);
    figure         = lowletter(figure);

    char mvdfigure = GETFIGURE(lastmove.topos);
    char mvdteam   = getteam(mvdfigure);
    mvdfigure      = lowletter(mvdfigure);

    if (team == mvdteam) return false;
    if (team == 0) return false;

    printf("Delta: %d | Team: %d | Moved: %d\n",delta,team,moved);
    switch (figure) {
        case 'p': {
            if (team == 1) {
                if (!((delta >= 7 && delta <= 9) || (delta >= 15 && delta <= 17))) return false;
            } else {
                if (!((delta <= -7 && delta >= -9) || (delta >= -15 && delta <= -17))) return false;
            }

            // X # X
            //   P
            if (delta_abs == 8 || delta_abs == 16) {
                if (tofig == '.') {
                    if (delta_abs == 16 && !moved) {
                        char skippedpos = frompos+(delta/2);
                        if (GETFIGURE(skippedpos) == '.') {
                            return true;
                        }
                    }
                    else if (delta_abs == 8) return true;
                }
            } else {
                if (tofig != '.') {
                    if (getteam(tofig) != team) {
                        return true;
                    }
                } else { // В проход пешки
                    char mvddelta     = lastmove.topos - lastmove.frompos;
                    char mvddelta_abs = abs(mvddelta);
                    if (mvdfigure == 'p' && mvddelta_abs == 16) {
                        return true;
                    }
                }
            }

            break;
        }

        case 'n': {
            //  15  16  17
            //  6    8  -6
            // -2 -1 N 1 2
            // -10  -8  10 
            // -15 -16 -17

            if (delta == 15 || delta == 17) {
                return true;
            }
            if (delta == 6 || delta == -10) {
                return true;
            }
            if (delta == -15 || delta == -17) {
                return true;
            }
            if (delta == -6 || delta == 10) {
                return true;
            }

            break;
        }

        case 'b': {
            //-18 -14
            //- 987
            //   b
            //  789
            //14   18

            int delta_col = abs((frompos % 8) - (topos % 8));
            int delta_row = abs((frompos / 8) - (topos / 8));

            if (delta_col == delta_row && delta_col > 0) {
                return true;
            }
            break;
        }

        case 'r': {
            // r  1  2  3  4  5  6  7
            // 8  9  10 11 12 13 14 15
            // 16 17 18 19 20 21 22 23
            // 24

            if (delta_abs / 8 && delta_abs % 8 == 0) {
                return true;
            }
            if (frompos / 8  == topos / 8) {
                return true;
            }

            break;
        }

        case 'q': {
            int delta_col = abs((frompos % 8) - (topos % 8));
            int delta_row = abs((frompos / 8) - (topos / 8));

            if (delta_col == delta_row && delta_col > 0) {
                return true;
            }
            if (delta_abs / 8 && delta_abs % 8 == 0) {
                return true;
            }
            if (frompos / 8  == topos / 8) {
                return true;
            }

            break;
        }

        case 'k': {
            //###
            //#k#
            //###

            if (delta_abs == 1 || (delta_abs >= 7 && delta_abs <= 9)) {
                return true;
            }

            break;
        }
    }
    return false;
}
