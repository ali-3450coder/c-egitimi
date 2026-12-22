/* arena.c - arena.h'de bildirilen bump allocator'in implementasyonu.
 * Tum allocator uc tam sayi islemidir: imleci yukari hizala, sinir kontrolu
 * yap, ilerlet. malloc'tan daha hizli olmasinin SEBEBI budur - bin yok,
 * blok-basi metadata yok, kilitleme yok. M07.2 Bolum 5. */
#include "arena.h"
#include <stdint.h>

void arena_init(struct arena *a, void *buf, size_t cap)
{
    a->base = buf;
    a->cap  = cap;
    a->used = 0;
}

void *arena_alloc(struct arena *a, size_t size, size_t align)
{
    /* Bir sonraki bos ADRESI (sadece offset'i degil) 'align'a yukari hizala.
     * base'in kendisi hizasiz olabilir, bu yuzden mutlak adresi yuvarlamaliyiz. */
    uintptr_t curr    = (uintptr_t)(a->base + a->used);
    uintptr_t aligned = (curr + (align - 1)) & ~(uintptr_t)(align - 1);
    size_t    pad     = (size_t)(aligned - curr);

    /* Overflow-guvenli sinir kontrolu (used <= cap degismez kuraldir):
     * tek basina padding, veya padding+size cap'i asacaksa reddet. */
    if (pad > a->cap - a->used || size > a->cap - a->used - pad) {
        return NULL;
    }
    a->used += pad + size;
    return (void *)aligned;
}

void arena_reset(struct arena *a)
{
    a->used = 0;
}
