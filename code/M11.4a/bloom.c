/* bloom.c - DOUBLE HASHING ile Bloom filtresi: k bit pozisyonunu iki temel
 * hash'ten h1 + i*h2 (i = 0..k-1) formuluyle turetir; boylece k adet bagimsiz
 * hash fonksiyonuna gerek kalmaz. add o bitleri set eder; maybe herhangi bir
 * bit 0 oldugu anda false doner (o anahtar kesinlikle hic eklenmemis). M11.4a Bolum 5. */
#include "bloom.h"
#include <stdlib.h>
#include <stdint.h>

struct bloom {
    unsigned char *bits;
    size_t         nbits;
    int            k;
};

static uint_fast32_t fnv1a(const char *s)
{
    uint_fast32_t h = 2166136261u;
    for (; *s != '\0'; s++) {
        h ^= (unsigned char)*s;
        h *= 16777619u;
    }
    return h & 0xffffffffu;
}

static uint_fast32_t djb2(const char *s)
{
    uint_fast32_t h = 5381u;
    for (; *s != '\0'; s++) {
        h = ((h << 5) + h) + (unsigned char)*s;    /* h*33 + c */
    }
    return h & 0xffffffffu;
}

struct bloom *bloom_new(size_t nbits, int k)
{
    if (nbits == 0 || k <= 0) {
        return NULL;
    }
    struct bloom *b = malloc(sizeof *b);
    if (b == NULL) {
        return NULL;
    }
    b->bits = calloc((nbits + 7) / 8, 1);
    if (b->bits == NULL) {
        free(b);
        return NULL;
    }
    b->nbits = nbits;
    b->k = k;
    return b;
}

void bloom_add(struct bloom *b, const char *key)
{
    uint_fast32_t h1 = fnv1a(key);
    uint_fast32_t h2 = djb2(key);
    for (int i = 0; i < b->k; i++) {
        size_t bit = (size_t)((h1 + (uint_fast32_t)i * h2) % b->nbits);
        b->bits[bit / 8] |= (unsigned char)(1u << (bit % 8));
    }
}

bool bloom_maybe(const struct bloom *b, const char *key)
{
    uint_fast32_t h1 = fnv1a(key);
    uint_fast32_t h2 = djb2(key);
    for (int i = 0; i < b->k; i++) {
        size_t bit = (size_t)((h1 + (uint_fast32_t)i * h2) % b->nbits);
        if ((b->bits[bit / 8] & (unsigned char)(1u << (bit % 8))) == 0) {
            return false;                          /* kesinlikle hic eklenmedi */
        }
    }
    return true;                                   /* muhtemelen mevcut */
}

size_t bloom_bits_set(const struct bloom *b)
{
    size_t set = 0;
    for (size_t i = 0; i < b->nbits; i++) {
        if (b->bits[i / 8] & (unsigned char)(1u << (i % 8))) {
            set++;
        }
    }
    return set;
}

void bloom_free(struct bloom *b)
{
    if (b == NULL) {
        return;
    }
    free(b->bits);
    free(b);
}
