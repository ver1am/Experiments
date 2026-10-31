#include "windows.h"
#include "render.h"
#include "engine.h"

#include <stdio.h>   // Здесь живут FILE, fopen, fread, fclose, printf
#include <stdlib.h>  // Здесь живут malloc и free
#include "images.h"

GLuint Load_BMP(const char* filepath, int* width, int* height) {
    FILE* file = fopen(filepath, "rb");
    if (!file) {
        printf("Не удалось открыть файл!\n");
        return 0;
    }

    BMPHeader header;
    fread(&header, sizeof(BMPHeader), 1, file);

    if (header.fileType != 0x4D42 || header.compression != 0) {
        printf("Ошибка: это не валидный несжатый BMP файл!\n");
        fclose(file);
        return 0;
    }

    if (width != nullptr || height != nullptr) {
        *width  = header.width;
        *height = header.height;
    }

    unsigned char* pixels = (unsigned char*)malloc(header.imageSize);

    // Переходим ровно на ту позицию в файле, где начинаются пиксели
    fseek(file, header.offsetData, SEEK_SET);
    
    // Читаем все пиксели в оперативную память одной строчкой!
    fread(pixels, header.imageSize, 1, file);
    
    fclose(file);

    // (Важный нюанс: BMP хранит цвета как BGR, а не RGB, 
    // поэтому при желании ты можешь своими руками в цикле поменять местами 1-й и 3-й байты у каждого пикселя)

    // Закидываем в OpenGL
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, header.width, header.height, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, pixels);

    free(pixels);

    return textureID;
}