/* arena.c — arena.h'deki bump allocator'in implementasyonu.
 *
 * Sicak yol uc tam sayi islemidir: imleci yukari hizala, sinir-kontrol, ilerle.
 * malloc'u yenmesinin sebebi budur - bin yok, blok-basi metadata yok, kilit yok.
 * marker'lar onu kapsamli bir allocator yapar: gecici bir fazdan once mark et,
 * sonra rewind. M19.1 Bolum 5 (M07.2'yi olgunlastirir). */
#include "arena.h"
#include <stdint.h>
#include <string.h>

void arena_init(struct arena *a, void *buf, size_t cap)
{
    a->base = buf;
    a->cap  = cap;
    a->used = 0;
}

void *arena_alloc(struct arena *a, size_t size, size_t align)
{
    if (a == NULL || a->base == NULL || align == 0 || (align & (align - 1u)) != 0) {
        return NULL;                 /* align sifirdan buyuk ikinin kuvveti olmali */
    }
    /* Sonraki bos ADRESI (offset degil) sarmasiz olarak align'a yukari hizala. */
    uintptr_t curr = (uintptr_t)(a->base + a->used);
    uintptr_t rem  = curr & (align - 1u);
    size_t    pad  = (rem == 0) ? 0 : (size_t)(align - rem);
    uintptr_t aligned = curr + pad;

    /* Tasma-guvenli sinir kontrolu (used <= cap degismezdir):
     * yalnizca padding, ya da padding+size cap'i asacaksa reddet. */
    if (pad > a->cap - a->used || size > a->cap - a->used - pad) {
        return NULL;
    }
    a->used += pad + size;
    return (void *)aligned;
}

/* Tasma-kontrollu dizi boyutu (calloc sozlesmesi, M07.1). 0 tasmayi bildirir. */
static size_t checked_mul(size_t count, size_t size)
{
    if (size != 0 && count > SIZE_MAX / size) {
        return 0;
    }
    return count * size;
}

void *arena_calloc(struct arena *a, size_t count, size_t size, size_t align)
{
    size_t bytes = checked_mul(count, size);
    if (count != 0 && bytes == 0) {
        return NULL;                 /* carpim tasti: reddet */
    }
    void *p = arena_alloc(a, bytes, align);
    if (p != NULL) {
        memset(p, 0, bytes);
    }
    return p;
}

arena_marker arena_mark(const struct arena *a)
{
    return a->used;
}

void arena_rewind(struct arena *a, arena_marker m)
{
    if (m < a->used) {               /* bayat/ileri marker'lari yok say */
        a->used = m;
    }
}

void arena_reset(struct arena *a)
{
    a->used = 0;
}

size_t arena_used(const struct arena *a)
{
    return a->used;
}

size_t arena_remaining(const struct arena *a)
{
    return a->cap - a->used;
}
