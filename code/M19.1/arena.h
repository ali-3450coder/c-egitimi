/* arena.h — memkit capstone: bir bump (arena / region) allocator.
 *
 * Cagiranin sagladigi bir tampona tek bir offset'i ilerleterek bellek dagit.
 * Tahsis O(1) ve neredeyse bedava; nesne-basi free YOKTUR. Bellegi arena_reset()
 * ile toplu geri alirsin, ya da arena_mark()/arena_rewind() ile kaydedilmis bir
 * noktaya geri sararsin (kapsamli / gecici tahsisler). Backing bellek yasam
 * suresi cagirana aittir. M07.2 Bolum 5'i isaretciler (markers) + introspection ile
 * olgunlastirir. [PLATFORM: tasinabilir ISO C17] */
#ifndef MEMKIT_ARENA_H
#define MEMKIT_ARENA_H

#include <stddef.h>

struct arena {
    unsigned char *base;   /* backing bolgenin basi (cagirana ait)         */
    size_t         cap;    /* toplam kullanilabilir bayt                   */
    size_t         used;   /* su ana kadar dagitilan bayt (degismez: used<=cap) */
};

/* Kaydedilmis bir arena konumu. Opaque size_t; yalnizca arena_mark() degerlerini gecir. */
typedef size_t arena_marker;

/* Cagiranin sagladigi 'cap' baytlik bir tamponu benimse. Tahsis yapmaz. */
void arena_init(struct arena *a, void *buf, size_t cap);

/* 'align'a (ikinin kuvveti) hizali 'size' bayt doner, ya da arena istegi
 * karsilayamiyorsa NULL. Donen blok sifirlanmaz. */
void *arena_alloc(struct arena *a, size_t size, size_t align);

/* 'count' * 'size' baytlik bir dizi icin arena_alloc gibi, sifir-baslatilmis.
 * count*size tasarsa reddeder (NULL doner) - calloc sozlesmesi (M07.1). */
void *arena_calloc(struct arena *a, size_t count, size_t size, size_t align);

/* Su anki konumu kaydet; boylece sonraki bir arena_rewind() bu cagridan sonra
 * tahsis edilen her seyi O(1)'de free eder. */
arena_marker arena_mark(const struct arena *a);

/* Kaydedilmis bir marker'a geri sar. Mark'tan sonra dagitilan isaretciler artik
 * dangling'dir - onlari free edilmis say. Su anki konumu asan marker'lari yok sayar. */
void arena_rewind(struct arena *a, arena_marker m);

/* Her tahsisi O(1)'de geri al. Basa geri sarmaya esdegerdir. */
void arena_reset(struct arena *a);

/* Introspection: dagitilan bayt, ve hala kullanilabilir bayt. */
size_t arena_used(const struct arena *a);
size_t arena_remaining(const struct arena *a);

#endif /* MEMKIT_ARENA_H */
