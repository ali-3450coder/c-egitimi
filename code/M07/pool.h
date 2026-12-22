/* pool.h — sabit-boyutlu blok (pool / free-list) allocator. Her blok ayni
 * boyuttadir; bu yuzden hem alloc hem free, intrusive bir serbest liste
 * uzerinde O(1) isaretci push/pop'udur - ve SIFIR fragmentasyon vardir. Cok
 * sayida ayni-tip nesne (liste dugumleri, ag paketleri, parcaciklar) icin
 * idealdir. M07.2 Bolum 5. */
#ifndef POOL_H
#define POOL_H

#include <stddef.h>

struct pool {
    unsigned char *base;        /* cagirana ait backing tampon */
    size_t         block_size;  /* blok basi bayt (>= sizeof(void*)) */
    size_t         count;       /* blok sayisi */
    void          *free_list;   /* intrusive serbest listenin basi */
};

/* 'buf'u 'block_size' boyutunda 'count' bloga bol ve serbest listeye dizin.
 * block_size >= sizeof(void*) olmali (serbest bir blok next-isaretciyi kendi
 * icinde tutar) ve isaretci hizalamasinin kati olmali; 'buf' uygun hizali
 * olmali. 0 doner, ya da kotu block_size'da -1. */
int pool_init(struct pool *p, void *buf, size_t block_size, size_t count);

/* Bir blogu cikar/pop (O(1)), ya da pool tukendiyse NULL. */
void *pool_alloc(struct pool *p);

/* Bir blogu geri koy/push (O(1)). 'block' bu pool'dan gelmis olmali. */
void pool_free(struct pool *p, void *block);

#endif /* POOL_H */
