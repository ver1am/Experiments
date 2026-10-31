#include "windows.h"

bool write_file(HANDLE handle,const unsigned char* bytes,DWORD size) {
    DWORD bytesWritten;

    WriteFile(handle, bytes, size, &bytesWritten, NULL);

    return size == bytesWritten;
}

bool out_console(const char* text,DWORD size) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    return write_file(hConsole,text,size);
}

bool read_console(char buffer[]) {
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD charsRead = 0;

    return ReadConsoleA(hInput, buffer, 256, &charsRead, NULL);
}

// CREATE_NEW
// CREATE_ALWAYS
// OPEN_EXISTING
// OPEN_ALWAYS
// TRUNCATE_EXISTING
bool writeto_file(const char* filename,const unsigned char* bytes,DWORD size,char CreationDispositon,bool append) {
    HANDLE hFile = CreateFileA(
        filename,                // Имя файла
        GENERIC_WRITE,           // Доступ на запись
        0,                       // Без совместного доступа
        NULL,                    // Безопасность по умолчанию
        CreationDispositon,      
        FILE_ATTRIBUTE_NORMAL,   // Обычный файл
        NULL                     // Шаблон атрибутов
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    if (append) {
        SetFilePointer(hFile, 0, NULL, FILE_END);
    }

    write_file(hFile,bytes,size);

    CloseHandle(hFile);
    return true;
}