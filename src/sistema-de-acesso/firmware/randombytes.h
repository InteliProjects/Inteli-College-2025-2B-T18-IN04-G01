#ifndef RANDOMBYTES_H
#define RANDOMBYTES_H

#include <stddef.h>
#include <stdint.h>

// Isso diz ao compilador C++: "Não mude o nome dessa função, deixe como C puro"
#ifdef __cplusplus
extern "C" {
#endif

int randombytes(uint8_t *out, size_t outlen);

#ifdef __cplusplus
}
#endif

#endif