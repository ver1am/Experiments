#include "stdio.h"
#include "stdint.h"

typedef struct {
    unsigned char mantissa : 4;
    unsigned char exponent : 3;
    unsigned char sign     : 1;
} myfloat;

myfloat tomyfloat(char left, unsigned char drobnaya, char nulley) {
    myfloat flot = {0};

    // 1. Определяем знак и берем модуль целой части
    if (left < 0) {
        flot.sign = 1;
        left = -left;
    }

    // 2. Переводим дробную часть в 4 бита (масштаб 100, если нет ведущих нулей)
    // Например: 25 -> 0.25 -> 0b0100
    unsigned int scale = 100;
    for (char i = 0; i < nulley; i++) {
        scale *= 10;
    }
    if (nulley == 0 && drobnaya < 10) {
        drobnaya *= 10; // Если передали (2, 5, 0) как 2.5
    }

    unsigned char frac = 0;
    for (char i = 0; i < 4; i++) {
        drobnaya *= 2;
        frac <<= 1;
        if (drobnaya >= scale) {
            drobnaya -= scale;
            frac |= 1;
        }
    }

    // 3. Склеиваем целую и дробную части в одно 8-битное число формата Q4.4
    // Для 2.25: (2 << 4) | 0b0100 = 0b00100100 (0x24)
    uint16_t raw = ((uint16_t)left << 4) | frac;

    // Обработка нуля
    if (raw == 0) {
        return flot;
    }

    // 4. Ищем позицию старшей единицы (MSB)
    int msb = 0;
    for (int i = 11; i >= 0; i--) {
        if ((raw >> i) & 1) {
            msb = i;
            break;
        }
    }

    // 5. Вычисляем экспоненту (4-й бит — это граница точки, т.е. 2^0)
    // Bias для 3-битной экспоненты = 3
    int real_exp = msb - 4;
    flot.exponent = real_exp + 3;

    // 6. Вырезаем 4 бита мантиссы сразу ПОСЛЕ старшей единицы (скрытая единица отбрасывается)
    if (msb >= 4) {
        flot.mantissa = (raw >> (msb - 4)) & 0x0F;
    } else {
        flot.mantissa = (raw << (4 - msb)) & 0x0F;
    }

    return flot;
}

int main() {
    myfloat f = tomyfloat(2, 25, 0);

    printf("Sign:     %u\n", f.sign);
    printf("Exponent: %u (binary: %u%u%u)\n", f.exponent, (f.exponent >> 2) & 1, (f.exponent >> 1) & 1, f.exponent & 1);
    printf("Mantissa: %u (binary: %u%u%u%u)\n", f.mantissa, (f.mantissa >> 3) & 1, (f.mantissa >> 2) & 1, (f.mantissa >> 1) & 1, f.mantissa & 1);
    printf("Raw byte: 0x%02X\n", *(unsigned char *)&f);

    printf("Float:    ");
    if (f.sign == 1) {
        printf("-");
    }
    
    

    return 0;
}