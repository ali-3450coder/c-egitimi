/* pool.c — pool.h'deki sabit-boyutlu pool'un implementasyonu.
 *
 * Puf nokta INTRUSIVE serbest listedir: serbest bir blogun ise yarar icerigi
 * yoktur, bu yuzden "sonraki serbest blok" isaretcisini onun ilk baytlarina
 * saklariz - dolayisiyla block_size >= sizeof(void*). Naif M07.2 pool'unun
 * aksine, buradaki pool_free() isaretciye guvenmeden once onu DOGRULAR (sinir +
 * blok hizasi): yabanci ya da hizasiz bir isaretci izlenecek bir bag degil, bir
 * bozulma sinyalidir. M19.1 Bolum 5. */
#include "pool.h"
#include <stdalign.h>
#include <stdint.h>

int pool_init(struct pool *p, void *buf, size_t block_size, size_t count)
{
    if (p == NULL || buf == NULL || block_size < sizeof(void *) || count == 0) {
        return -1;                       /* bir bag gomulemez / bos pool */
    }
    if (count > SIZE_MAX / block_size) {
        return -1;                       /* count * block_size tasmasi */
    }
    if (((uintptr_t)buf % alignof(void *)) != 0 ||
        (block_size % alignof(void *)) != 0) {
        return -1;                       /* gomulu free-list isaretci hizasi ister */
    }
    p->base       = buf;
    p->block_size = block_size;
    p->count      = count;
    p->in_use     = 0;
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
    p->in_use++;
    return block;
}

int pool_free(struct pool *p, void *block)
{
    if (p == NULL || block == NULL || p->in_use == 0) {
        return -1;
    }
    uintptr_t addr = (uintptr_t)block;
    uintptr_t base = (uintptr_t)p->base;
    uintptr_t end  = base + p->count * p->block_size;
    if (addr < base || addr >= end) {
        return -1;                       /* isaretci bu pool'dan degil */
    }
    size_t offset = (size_t)(addr - base);
    if (offset % p->block_size != 0) {
        return -1;                       /* blok sinirinda degil */
    }
    /* Cift serbest birakmayi yakala (egitim pool'u icin O(n) free-list taramasi;
     * uretim allocator'lari bunu O(1) bitmap/tag ile yapar). */
    for (void *cur = p->free_list; cur != NULL; cur = *(void **)cur) {
        if (cur == block) {
            return -1;                   /* double-free reddedildi */
        }
    }

    *(void **)block = p->free_list;      /* push: block->next = head */
    p->free_list = block;
    p->in_use--;
    return 0;
}

size_t pool_available(const struct pool *p)
{
    return p->count - p->in_use;
}

size_t pool_in_use(const struct pool *p)
{
    return p->in_use;
}
