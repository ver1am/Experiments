#include <windows.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// Отключаем выравнивание структур для точного соответствия байтам файла
#pragma pack(push, 1)

// Главный заголовок файла (Offset Table - 12 байт)
typedef struct {
    uint32_t sfntVersion;   // 0x00010000 для TrueType или 'OTTO' для CFF
    uint16_t numTables;     // Количество таблиц в шрифте
    uint16_t searchRange;
    uint16_t entrySelector;
    uint16_t rangeShift;
} TTF_OffsetTable;

// Запись в каталоге таблиц (Table Record - 16 байт)
typedef struct {
    char     tag[4];        // Имя таблицы (например, "head", "name", "cmap")
    uint32_t checkSum;      // Контрольная сумма
    uint32_t offset;        // Смещение от начала файла в байтах
    uint32_t length;        // Длина таблицы в байтах
} TTF_TableRecord;

typedef struct {
    struct {
        uint16_t platform;
        uint16_t encoding;
    } planEnc;
    uint32_t offset;
} TTF_EncodingRecord;

#pragma pack(pop)

int main(void) {
    // 1. Открываем файл шрифта через WinAPI
    HANDLE hFile = CreateFileA(
        "C:\\Windows\\Fonts\\arial.ttf",
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        printf("Ошибка открытия файла. Код: %lu\n", GetLastError());
        return 1;
    }

    // 2. Читаем главный заголовок (Offset Table)
    TTF_OffsetTable offsetTable;
    DWORD bytesRead = 0;

    if (!ReadFile(hFile, &offsetTable, sizeof(TTF_OffsetTable), &bytesRead, NULL) || 
        bytesRead != sizeof(TTF_OffsetTable)) {
        printf("Ошибка чтения заголовка.\n");
        CloseHandle(hFile);
        return 1;
    }

    // Переводим значения из Big-Endian в Little-Endian
    uint32_t version   = _byteswap_ulong(offsetTable.sfntVersion);
    uint16_t numTables = _byteswap_ushort(offsetTable.numTables);

    printf("Version sfnt: 0x%08X\n", version);
    printf("Num of tablic: %u\n\n", numTables);

    // 3. Читаем каталог таблиц (Table Directory)
    printf("Tag  | Offset     | Size   (byte)\n");
    printf("-----+------------+--------------\n");

    for (uint16_t i = 0; i < numTables; i++) {
        TTF_TableRecord record;
        if (!ReadFile(hFile, &record, sizeof(TTF_TableRecord), &bytesRead, NULL) || 
            bytesRead != sizeof(TTF_TableRecord)) {
            break;
        }

        uint32_t offset = _byteswap_ulong(record.offset);
        uint32_t length = _byteswap_ulong(record.length);

        // Тег состоит из 4 символов без нуль-терминатора, поэтому используем %.4s
        printf("%.4s | 0x%08X | %u\n", record.tag, offset, length);
    }

    uint16_t u16; DWORD br;
    SetFilePointer(hFile, 0x000217AC+2, NULL, FILE_BEGIN);
    ReadFile(hFile, &u16, 2, &br, NULL);
    u16 = _byteswap_ushort(u16);
    printf("%u\n", u16);

    uint32_t subOff = 0;
    for (int i = 0; i < u16; i++) {
        TTF_EncodingRecord EncRec = {};
        ReadFile(hFile, &EncRec, sizeof(TTF_EncodingRecord), &br, NULL);

        uint16_t plat = _byteswap_ushort(EncRec.planEnc.platform);
        uint16_t enc  = _byteswap_ushort(EncRec.planEnc.encoding);
        uint32_t off  = _byteswap_ulong(EncRec.offset);

        printf("Record %d: Platform=%u, Encoding=%u, Offset=0x%X\n", i, plat, enc, off);

        // Ищем пару Platform = 3 (Windows) и Encoding = 1 (Unicode)
        if (plat == 3 && enc == 1) {
            subOff = 0x000217AC + off;
        }
    }
    printf("Selected Windows subtable at: 0x%08X\n", subOff);

    uint16_t segCountX2 = 0;
    SetFilePointer(hFile, subOff + 6, NULL, FILE_BEGIN);
    ReadFile(hFile, &segCountX2, 2, &br, NULL);
    uint16_t segCount = _byteswap_ushort(segCountX2) / 2;
    printf("Segcount: %u\n",segCount);

    uint16_t endCode[segCount * 2]       = {};
    uint16_t startCode[segCount * 2]     = {};
    int16_t  idDelta[segCount * 2]       = {};
    uint16_t idRangeOffset[segCount * 2] = {};

    SetFilePointer(hFile, subOff + 14, NULL, FILE_BEGIN); // Сразу за 14-байтной шапкой
    ReadFile(hFile, endCode, segCount * 2, &br, NULL);
    SetFilePointer(hFile, 2, NULL, FILE_CURRENT);         // Пропускаем 2 пустых байта
    ReadFile(hFile, startCode, segCount * 2, &br, NULL);
    ReadFile(hFile, idDelta, segCount * 2, &br, NULL);

    uint32_t rangeOffsetPos = SetFilePointer(hFile, 0, NULL, FILE_CURRENT);
    ReadFile(hFile, idRangeOffset, segCount * 2, &br, NULL);

    // 3. Ищем нашу букву (например, 'A' или русскую L'Я')
    uint16_t targetChar = L'A'; 
    uint16_t glyphID = 0;

    for (uint16_t i = 0; i < segCount; i++) {
        uint16_t end   = _byteswap_ushort(endCode[i]);
        uint16_t start = _byteswap_ushort(startCode[i]);

        if (targetChar >= start && targetChar <= end) {
            int16_t  delta = (int16_t)_byteswap_ushort(idDelta[i]);
            uint16_t rOff  = _byteswap_ushort(idRangeOffset[i]);

            if (rOff == 0) {
                glyphID = targetChar + delta; // Простой сдвиг
            } else {
                // Берем ID из таблицы по смещению
                uint32_t addr = rangeOffsetPos + i * 2 + rOff + (targetChar - start) * 2;
                SetFilePointer(hFile, addr, NULL, FILE_BEGIN);
                ReadFile(hFile, &glyphID, 2, &br, NULL);
                glyphID = _byteswap_ushort(glyphID) + delta;
            }
            break;
        }
    }

    printf("Glyph ID for '%lc': %u\n", targetChar, glyphID);

    // 1. Берем смещение буквы #601 из таблицы loca (0x00025EC0)
    uint32_t offset = 0;
    SetFilePointer(hFile, 0x00025EC0 + glyphID * 4, NULL, FILE_BEGIN);
    ReadFile(hFile, &offset, 4, &br, NULL);
    offset = _byteswap_ulong(offset);

    // 2. Читаем заголовок буквы (10 байт: контуры и рамка BBox) из glyf (0x0002A5D4)
    int16_t hdr[5]; 
    SetFilePointer(hFile, 0x0002A5D4 + offset, NULL, FILE_BEGIN);
    ReadFile(hFile, hdr, 10, &br, NULL);

    int16_t contours = _byteswap_ushort(hdr[0]);
    int16_t xMin     = _byteswap_ushort(hdr[1]);
    int16_t yMin     = _byteswap_ushort(hdr[2]);
    int16_t xMax     = _byteswap_ushort(hdr[3]);
    int16_t yMax     = _byteswap_ushort(hdr[4]);

    printf("Glyph #%u | Contours: %d | Box: [%d, %d] .. [%d, %d]\n", 
        glyphID, contours, xMin, yMin, xMax, yMax);

    if (contours == -1) {
        uint16_t comp[2];
        ReadFile(hFile, comp, 4, &br, NULL);
        uint16_t compFlags = _byteswap_ushort(comp[0]);
        uint16_t baseGlyph = _byteswap_ushort(comp[1]);
        printf("Composite glyph! Built from Glyph ID: %u (flags: 0x%04X)\n", baseGlyph, compFlags);

        // Читаем сдвиг (dx, dy) — раз стоят биты 0x0001 и 0x0002, это два int16_t
        int16_t args[2] = {0};
        if ((compFlags & 1) && (compFlags & 2)) {
            ReadFile(hFile, args, 4, &br, NULL);
            int16_t dx = (int16_t)_byteswap_ushort(args[0]);
            int16_t dy = (int16_t)_byteswap_ushort(args[1]);
            printf("Offset (dx, dy): (%d, %d)\n", dx, dy);
        }

        // Читаем масштаб (scaleX, scaleY) — бит 0x0040 (формат F2Dot14: делим на 16384.0f)
        if (compFlags & 0x0040) {
            int16_t scale[2] = {0};
            ReadFile(hFile, scale, 4, &br, NULL);
            float sx = (int16_t)_byteswap_ushort(scale[0]) / 16384.0f;
            float sy = (int16_t)_byteswap_ushort(scale[1]) / 16384.0f;
            printf("Scale (sx, sy): (%.2f, %.2f)\n", sx, sy);
        }
    } 
    else if (contours > 0) {
        // Для обычного глифа (например, если подставишь glyphID = 53) читаем координаты точек
        uint16_t* endPts = (uint16_t*)malloc(contours * 2);
        ReadFile(hFile, endPts, contours * 2, &br, NULL);
        uint16_t ptsCount = _byteswap_ushort(endPts[contours - 1]) + 1;

        uint16_t hintLen = 0;
        ReadFile(hFile, &hintLen, 2, &br, NULL);
        SetFilePointer(hFile, _byteswap_ushort(hintLen), NULL, FILE_CURRENT); // Пропуск хинтинга

        // Читаем оставшийся хвост глифа в буфер для быстрого разбора флагов и координат
        uint8_t* p = (uint8_t*)malloc(ptsCount * 5);
        ReadFile(hFile, p, ptsCount * 5, &br, NULL);
        uint8_t* startBuf = p;

        uint8_t* flags = (uint8_t*)malloc(ptsCount);
        for (int i = 0; i < ptsCount; i++) {
            flags[i] = *p++;
            if (flags[i] & 8) { uint8_t r = *p++; while (r--) flags[++i] = flags[i - 1]; }
        }

        int16_t* x = (int16_t*)malloc(ptsCount * 2);
        int16_t curX = 0, curY = 0;
        for (int i = 0; i < ptsCount; i++) {
            uint8_t f = flags[i];
            if (f & 2) curX += (f & 16) ? *p++ : -(*p++);
            else if (!(f & 16)) { curX += (int16_t)_byteswap_ushort(*(int16_t*)p); p += 2; }
            x[i] = curX;
        }
        for (int i = 0; i < ptsCount; i++) {
            uint8_t f = flags[i];
            if (f & 4) curY += (f & 32) ? *p++ : -(*p++);
            else if (!(f & 32)) { curY += (int16_t)_byteswap_ushort(*(int16_t*)p); p += 2; }
            printf("Pt %2d: (%4d, %4d) | curve: %d\n", i, x[i], curY, f & 1);
        }

        free(endPts); free(startBuf); free(flags); free(x);
    }

    CloseHandle(hFile);
    return 0;
}