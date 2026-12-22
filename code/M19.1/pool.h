/* pool.h — memkit capstone: sabit-boyutlu blok (pool / free-list) allocator.
 *
 * Her blok ayni boyuttadir; boylece hem alloc hem free O(1) intrusive free-list
 * push/pop'udur - ve SIFIR fragmentasyon vardir. Cok sayida ayni-tip nesne
 * (liste dugumleri, paketler, parcaciklar) icin idealdir. M07.2 Bolum 5'i
 * dogrulayan bir free (yabanci / hizasiz isaretcileri reddeder) ve canli-sayim
 * introspection'i ile olgunlastirir. [PLATFORM: tasinabilir ISO C17] */
#ifndef MEMKIT_POOL_H
#define MEMKIT_POOL_H

#include <stddef.h>

struct pool {
    unsigned char *base;        /* cagirana ait backing tampon            */
    size_t         block_size;  /* blok basi bayt (>= sizeof(void*))      */
    size_t         count;       /* blok sayisi                            */
    size_t         in_use;      /* su an dagitilmis blok                  */
    void          *free_list;   /* intrusive serbest listenin basi        */
};

/* 'buf'u 'block_size' boyutunda 'count' bloga bol ve serbest listeye dizin.
 * block_size >= sizeof(void*) olmali; 'buf' uygun hizali olmali. 0 doner, ya da
 * kotu block_size / sifir count'ta -1. */
int pool_init(struct pool *p, void *buf, size_t block_size, size_t count);

/* Bir blogu cikar (O(1)), ya da pool tukendiyse NULL. */
void *pool_alloc(struct pool *p);

/* Bir blogu geri koy (O(1)). 'block'un bu pool icinde ve bir blok sinirinda
 * oldugunu DOGRULAR; basaride 0, isaretci yabanci ya da hizasizsa -1 doner
 * (bozuk/double-free girisimi guvenilmez, reddedilir). */
int pool_free(struct pool *p, void *block);

/* Introspection: kullanilabilir blok, ve su an kullanimda olan blok. */
size_t pool_available(const struct pool *p);
size_t pool_in_use(const struct pool *p);

#endif /* MEMKIT_POOL_H */
