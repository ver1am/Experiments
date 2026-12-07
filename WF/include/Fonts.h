#pragma pack(push, 1)

typedef struct {
    uint32_t sfntVersion;
    uint16_t numTables;     
    uint16_t searchRange;
    uint16_t entrySelector;
    uint16_t rangeShift;
} TTF_OffsetTable;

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

typedef struct {
    int16_t x;
    int16_t y;
    bool curve; // 1 in ttf is just a line
} PointL;

typedef struct {
    uint16_t ptsCount;
    PointL* pts;     // NEEDED TO free()!!!

    int16_t contours;
    struct {
        int16_t xMin;
        int16_t yMin;
    } Min;
    struct {
        int16_t xMax;
        int16_t yMax;
    } Max;
} PointsLetter;

uint16_t ttf_GetGlyphID(FileHandle hFile, wchar_t LETTER, uint8_t PLATFORM, uint8_t ENCODING);

PointsLetter ttf_GetPoints(FileHandle hFile, uint16_t glyphID);

uint32_t ttf_FindTableOffset(FileHandle hFile, const char *text);
