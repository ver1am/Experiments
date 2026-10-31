#pragma once

#pragma pack(push, 1) // Отключаем выравнивание памяти компилятором
struct BMPHeader {
    unsigned short fileType;     // Должно быть "BM" (0x4D42)
    unsigned int   fileSize;     // Размер файла
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int   offsetData;   // С какого байта начинается сама картинка (пиксели)
    
    // Info Header
    unsigned int   headerSize;   // Размер этого подзаголовка (обычно 40)
    int            width;        // Ширина в пикселях
    int            height;       // Высота в пикселях
    unsigned short planes;       // Должно быть 1
    unsigned short bpp;          // Бит на пиксель (обычно 24 для RGB или 32 для RGBA)
    unsigned int   compression;  // Тип сжатия (0 = без сжатия)
    unsigned int   imageSize;    // Размер картинки в байтах
};
#pragma pack(pop)

GLuint Load_BMP(const char *filepath, int *width, int *height);