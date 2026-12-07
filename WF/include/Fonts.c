#include "window.h"
#include "Fonts.h"

// bool open_font(const char* text) {
    
// }

///////
// TODO make cross-platform

uint16_t ttf_GetGlyphID(FileHandle hFile,wchar_t LETTER,uint8_t PLATFORM,uint8_t ENCODING) {
    DWORD br;

    uint32_t cmap = ttf_FindTableOffset(hFile,"cmap");

    uint16_t numPlatforms;
    SetFilePointer(hFile, cmap+2, NULL, FILE_BEGIN);
    ReadFile(hFile, &numPlatforms, 2, &br, NULL);
    numPlatforms = _byteswap_ushort(numPlatforms);

    uint32_t subOff = 0;
    for (uint16_t i = 0; i < numPlatforms; i++) {
        TTF_EncodingRecord EncRec = {};
        ReadFile(hFile, &EncRec, sizeof(TTF_EncodingRecord), &br, NULL);

        uint16_t plat = _byteswap_ushort(EncRec.planEnc.platform);
        uint16_t enc  = _byteswap_ushort(EncRec.planEnc.encoding);
        uint32_t off  = _byteswap_ulong(EncRec.offset);

        // printf("Record %d: Platform=%u, Encoding=%u, Offset=0x%X\n", i, plat, enc, off);

        // Ищем пару Platform = 3 (Windows) и Encoding = 1 (Unicode)
        if (plat == PLATFORM && enc == ENCODING) {
            subOff = cmap + off;
        }
    }
    printf("Selected Windows subtable at: 0x%08X\n", subOff);

    if (subOff == 0) return 0;

    /*
        Смещение от subOff	Размер	Поле	        Что хранит
        +0	                2 байта	format	        Номер формата (всегда 4).
        +2	                2 байта	length	        Общий размер субтаблицы в байтах.
        +4	                2 байта	language	    Код языка (для Windows обычно 0).
        +6	                2 байта	segCountX2	    Количество сегментов, умноженное на 2 (то, что вы уже прочитали).
        +8	                2 байта	searchRange	    Вспомогательное число для ускорения бинарного поиска (\(2 \times 2^{\lfloor \log_2(\text{segCount}) \rfloor}\)).
        +10	                2 байта	entrySelector	Еще одно число для бинарного поиска (\(\log_2(\text{searchRange} / 2)\)).
        +12	                2 байта	rangeShift	    Третье число для бинарного поиска (2 × segCount - searchRange).
    */
    uint16_t segCountX2 = 0;
    SetFilePointer(hFile, subOff + 6, NULL, FILE_BEGIN);
    ReadFile(hFile, &segCountX2, 2, &br, NULL);
    segCountX2 = _byteswap_ushort(segCountX2);

    uint16_t segCount = segCountX2 / 2;
    printf("Segcount: %u\n",segCount);

    uint16_t* mem = calloc(segCount * 4, sizeof(uint16_t));

    uint16_t* endCode       = mem;
    uint16_t* startCode     = mem + segCount;
    int16_t*  idDelta       = (int16_t*)(mem + segCount * 2);
    uint16_t* idRangeOffset = mem + segCount * 3;

    SetFilePointer(hFile, subOff + 14, NULL, FILE_BEGIN); // Сразу за 14-байтной шапкой
    ReadFile(hFile, endCode, segCountX2, &br, NULL);
    SetFilePointer(hFile, 2, NULL, FILE_CURRENT);         // Пропускаем 2 пустых байта
    ReadFile(hFile, startCode, segCountX2, &br, NULL);
    ReadFile(hFile, idDelta, segCountX2, &br, NULL);

    uint32_t rangeOffsetPos = SetFilePointer(hFile, 0, NULL, FILE_CURRENT);
    ReadFile(hFile, idRangeOffset, segCountX2, &br, NULL);

    uint16_t glyphID = 0;

    for (uint16_t i = 0; i < segCountX2 / 2; i++) {
        uint16_t end   = _byteswap_ushort(endCode[i]);
        uint16_t start = _byteswap_ushort(startCode[i]);

        if (LETTER >= start && LETTER <= end) {
            int16_t  delta = (int16_t)_byteswap_ushort(idDelta[i]);
            uint16_t rOff  = _byteswap_ushort(idRangeOffset[i]);

            if (rOff == 0) {
                glyphID = LETTER + delta; // Простой сдвиг
            } else {
                // Берем ID из таблицы по смещению
                uint32_t addr = rangeOffsetPos + i * 2 + rOff + (LETTER - start) * 2;
                SetFilePointer(hFile, addr, NULL, FILE_BEGIN);
                ReadFile(hFile, &glyphID, 2, &br, NULL);
                glyphID = _byteswap_ushort(glyphID) + delta;
            }
            break;
        }
    }

    printf("Glyph ID for '%lc': %u\n", LETTER, glyphID);

    free(mem);

    return glyphID;
}

// pts NEEDED TO free()!!
PointsLetter ttf_GetPoints(FileHandle hFile,uint16_t glyphID) {
    DWORD br;
    PointsLetter LetterRet = {};

    uint32_t loca = ttf_FindTableOffset(hFile,"loca");
    uint32_t glyf = ttf_FindTableOffset(hFile,"glyf");

    // TODO Проверять indexToLocFormat навсяк
    uint32_t offset = 0;
    SetFilePointer(hFile, loca + glyphID * 4, NULL, FILE_BEGIN);
    ReadFile(hFile, &offset, 4, &br, NULL);
    offset = _byteswap_ulong(offset);

    // 2. Читаем заголовок буквы (10 байт: контуры и рамка BBox) из glyf (0x0002A5D4)
    int16_t hdr[5]; 
    SetFilePointer(hFile, glyf + offset, NULL, FILE_BEGIN);
    ReadFile(hFile, hdr, 10, &br, NULL);

    int16_t contours = _byteswap_ushort(hdr[0]);
    int16_t xMin     = _byteswap_ushort(hdr[1]);
    int16_t yMin     = _byteswap_ushort(hdr[2]);
    int16_t xMax     = _byteswap_ushort(hdr[3]);
    int16_t yMax     = _byteswap_ushort(hdr[4]);

    printf("Glyph #%u | Contours: %d | Box: [%d, %d] .. [%d, %d]\n", 
        glyphID, contours, xMin, yMin, xMax, yMax);

    if (contours == -1) {

    } else if (contours > 0) {
        uint16_t* endPts = (uint16_t*)malloc(contours * 2);
        ReadFile(hFile, endPts, contours * 2, &br, NULL);
        uint16_t ptsCount = _byteswap_ushort(endPts[contours - 1]) + 1;

        PointL* ret = malloc(sizeof(PointL)*ptsCount); // The user should free the buffer
        LetterRet.ptsCount = ptsCount;
        LetterRet.pts      = ret;

        uint16_t hintLen = 0;
        ReadFile(hFile, &hintLen, 2, &br, NULL);
        SetFilePointer(hFile, _byteswap_ushort(hintLen), NULL, FILE_CURRENT); // Пропуск хинтинга

        uint8_t* p = (uint8_t*)malloc(ptsCount * 5);
        ReadFile(hFile, p, ptsCount * 5, &br, NULL);
        uint8_t* startBuf = p;

        uint8_t* flags = (uint8_t*)malloc(ptsCount);
        for (int i = 0; i < ptsCount; i++) {
            flags[i] = *p++;
            if (flags[i] & 8) { uint8_t r = *p++; while (r--) flags[++i] = flags[i - 1]; }
        }

        int16_t curX = 0, curY = 0;
        for (int i = 0; i < ptsCount; i++) {
            uint8_t f = flags[i];
            if (f & 2) curX += (f & 16) ? *p++ : -(*p++);
            else if (!(f & 16)) { curX += (int16_t)_byteswap_ushort(*(int16_t*)p); p += 2; }
            LetterRet.pts[i].x = curX;
        }
        for (int i = 0; i < ptsCount; i++) {
            uint8_t f = flags[i];
            if (f & 4) curY += (f & 32) ? *p++ : -(*p++);
            else if (!(f & 32)) { curY += (int16_t)_byteswap_ushort(*(int16_t*)p); p += 2; }
            LetterRet.pts[i].y     = curY;
            LetterRet.pts[i].curve = f & 1;
            printf("Pt %2d: (%4d, %4d) | onCurve: %d\n", i, LetterRet.pts[i].x, curY, f & 1);
        }

        free(endPts); free(startBuf); free(flags);
    }

    return LetterRet;
}

uint32_t ttf_FindTableOffset(FileHandle hFile,const char* text) {
    /*
        uint32_t sfntVersion;
        uint16_t numTables;     
        uint16_t searchRange;
        uint16_t entrySelector;
        uint16_t rangeShift;

        12 B
    */

    DWORD br;

    // TODO Cache
    uint16_t numTables = 0;

    SetFilePointer(hFile,4,NULL,FILE_BEGIN);
    ReadFile(hFile,&numTables,2,&br,NULL);
    numTables = _byteswap_ushort(numTables);

    /*
        char     tag[4];        // Имя таблицы (например, "head", "name", "cmap")
        uint32_t checkSum;      // Контрольная сумма
        uint32_t offset;        // Смещение от начала файла в байтах
        uint32_t length;        // Длина таблицы в байтах
    */
    SetFilePointer(hFile,12,NULL,FILE_BEGIN);
    for (uint16_t i = 0; i < numTables; i++) {
        char tag[4] = {};
        ReadFile(hFile,&tag,4,&br,NULL);

        if (tag[0] == text[0] && 
            tag[1] == text[1] && 
            tag[2] == text[2] && 
            tag[3] == text[3]) 
        {
            uint32_t offset = 0;
            SetFilePointer(hFile, 4, NULL, FILE_CURRENT);
            ReadFile(hFile, &offset, 4, &br, NULL);
            return _byteswap_ulong(offset);
        }

        SetFilePointer(hFile, 12, NULL, FILE_CURRENT);
    }

    return 0;
}