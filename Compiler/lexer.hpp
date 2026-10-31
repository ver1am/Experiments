#include "stdint.h"

struct Token {
    char txt[10];
};

#define IS_DELIMITER(ch) ((ch) == ' ' || (ch) == '\t' || (ch) == '\n' || (ch) == '\0')
#define STOP_ON_NULL(ch) ((ch) == '\0')

void lexer(const char* text,Token* tokens,uint8_t max_tokens);