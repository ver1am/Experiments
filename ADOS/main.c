#include "../opendows.h"

char Disk = 'A';

char buffer[200] = {};

int main() {
    // writeto_file("Test.os","Hello!",7,CREATE_ALWAYS);

    out_console("\033[H\033[J",7);

    out_console(&Disk,1);
    out_console(":\\>",4);
    read_console(buffer);
    out_console(buffer,200);
    // scanf("%s",test);
    // printf(test);
}