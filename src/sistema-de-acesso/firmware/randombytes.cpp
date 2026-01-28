#include "randombytes.h" // Inclui o header corrigido
#include <Arduino.h>     // Traz a função esp_random()

// A implementação é normal. O linker sabe que é C por causa do header.
int randombytes(uint8_t *out, size_t outlen) {
    while (outlen > 0) {
        uint32_t r = esp_random(); 
        size_t copylen = (outlen < 4) ? outlen : 4;
        
        for (size_t i = 0; i < copylen; i++) {
            out[i] = (uint8_t)(r & 0xFF);
            r >>= 8;
        }
        
        out += copylen;
        outlen -= copylen;
    }
    return 0;
}