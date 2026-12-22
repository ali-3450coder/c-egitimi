/* pool.c — pool.h'daki sabit-boyutlu pool'un implementasyonu. Puf noktasi
 * INTRUSIVE serbest listedir: su an serbest olan bir blogun ise yarar icerigi
 * yoktur; bu yuzden "sonraki serbest blok" isaretcisini onun ilk baytlarina
 * saklariz. block_size'in en az sizeof(void*) olmasinin sebebi budur.
 * M07.2 Bolum 5. */
#include "pool.h"

int pool_init(struct pool *p, void *buf, size_t block_size, size_t count)
{
    if (block_size < sizeof(void *)) {
        return -1;                       /* bir bag (link) gomulemez */
    }
    p->base       = buf;
    p->block_size = block_size;
    p->count      = count;
    p->free_list  = NULL;

    /* Her blogu serbest listeye diz (LIFO sirasi). */
    unsigned char *cur = buf;
    for (size_t i = 0; i < count; i++) {
        void *block = cur + i * block_size;
        *(void **)block = p->free_list;  /* next-isaretciyi blok icinde sakla */
        p->free_list = block;
    }
    return 0;
}

void *pool_alloc(struct pool *p)
{
    if (p->free_list == NULL) {
        return NULL;                     /* tukendi */
    }
    void *block = p->free_list;
    p->free_list = *(void **)block;      /* pop: head = block->next */
    return block;
}

void pool_free(struct pool *p, void *block)
{
    *(void **)block = p->free_list;      /* push: block->next = head */
    p->free_list = block;
}
