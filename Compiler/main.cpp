#include "lexer.hpp"
#include "stdio.h"

int main(int argc, char* argv[]) {
    Token tokens[10];

    char txt[30] = {0};
    scanf("%29[^\n]",txt);

    lexer(txt,tokens,10);

    return 0;
}