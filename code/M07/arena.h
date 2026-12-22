/* arena.h - bir bump (arena/region) allocator: cagiranin sagladigi bir
 * buffer icinde tek bir offset'i ilerleterek bellek dagitir. Ayirma O(1) ve
 * neredeyse bedavadir; nesne-basi free YOKTUR - arena_reset() ile HER SEYI
 * bir kerede geri alirsin. Arkadaki bellegin omru cagirana aittir.
 * M07.2 Bolum 3/Bolum 5. */
#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

struct arena {
    unsigned char *base;   /* arkadaki bolgenin baslangici (cagirana ait) */
    size_t         cap;    /* toplam kullanilabilir bayt */
    size_t         used;   /* simdiye kadar dagitilan bayt (degismez: used<=cap) */
};

/* Cagiranin sagladigi 'cap' baytlik bir buffer'i sahiplen. Ayirma yapmaz. */
void arena_init(struct arena *a, void *buf, size_t cap);

/* 'align'a (ikinin bir kuvveti) hizalanmis 'size' bayt dondur, ya da arena
 * istegi karsilayamiyorsa NULL. Donen blok SIFIRLANMAZ. */
void *arena_alloc(struct arena *a, size_t size, size_t align);

/* Her ayirmayi O(1)'de geri al. Onceden dagitilan pointer'lar artik
 * dangling'dir - onlari free edilmis say. Arkadaki buffer'a dokunulmaz. */
void arena_reset(struct arena *a);

#endif /* ARENA_H */
