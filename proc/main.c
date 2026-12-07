#include "stdio.h"
#include "stdint.h"
#include <stdlib.h>

enum {
    MOVR = 0x10,
    MOVP = 0x11,

    PUSH = 0x20,
    POP  = 0x30,

    ADDI = 0x40, // ADD to number
    ADDR = 0x41, // ADD toreg reg

    SUB  = 0x50,

    IF   = 0x60,

    JMP  = 0x70, // JMP num
} CMDS;

enum {
    AA = 0x00,
    AB = 0x01,
    AC = 0x02
} REGS;

const uint8_t bytecode[] = {MOVP,0x05,0x10};

int main() {
    uint8_t* RAM = malloc(100);

    uint8_t regs[3] = {};

    bool ifbit = 0;

    int pc = 0;
    int sp = 100; // Снизу вверх стек

    while (pc < sizeof(bytecode)) {
        uint8_t byte = bytecode[pc];
        printf("0x%02X\n",byte);
        printf("pc: 0x%02X\n",pc);

        switch (byte) {
            case MOVR: {
                byte = bytecode[++pc];
                regs[byte] = bytecode[++pc];
            }

            case MOVP: {
                byte = bytecode[++pc];
                RAM[byte] = bytecode[++pc];
            }

            case PUSH: {
                byte = bytecode[++pc];
                RAM[--sp] = regs[byte];
            }

            case POP: {
                byte = bytecode[++pc];
                regs[byte] = RAM[sp++];
            }

            case ADDI: {
                byte = bytecode[++pc];
                regs[byte] += bytecode[++pc];
            }

            case ADDR: {
                byte = bytecode[++pc];
                regs[byte] += regs[bytecode[++pc]];
            }
        }
        pc++;
    }

    free(RAM);
}