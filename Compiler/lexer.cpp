#include "lexer.hpp"
#include <string.h>

void lexer(const char* text, Token* tokens, uint8_t max_tokens) {
    uint8_t id = 0;
    uint8_t lastc = 0;

    for (uint8_t c = 0;;c++) {
        if (IS_DELIMITER(text[c])) {
            if (id < max_tokens) {
                uint8_t len = c - lastc;

                if (len > 0) {
                    memcpy(tokens[id].txt,&text[lastc],len);
                    tokens[id].txt[c-lastc] = '\0';
                    id++;
                }
            }

            if (text[c] == '\0') break;
            lastc = c + 1;
        }
    }

    tokens[id].txt[0] = 0;
}