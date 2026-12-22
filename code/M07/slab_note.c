/* slab_note.c — slab fikrinin (Linux kmem_cache / kmalloc) ogretici bir
 * ISKELETI. Bir slab TEK bir sabit tipten cok sayida nesneyi onbellekler
 * (cache), bu yuzden tahsis yalnizca onceden-kesilmis bir nesneyi cikarmaktir
 * ve free edilen nesne aninda yeniden kullanim icin "tip-bicimli" kalir.
 * pool.c ile ayni serbest-liste mekanigi uzerine kurulu, ama serbest liste
 * indeksler olarak saklanip tip-basi cercevelenir.
 * [KAVRAMSAL - production SLUB degil: kernel per-CPU cache, slab coloring,
 *  kurucular ve reclaim ekler.] M07.2 Bolum 5/Bolum 10. */
#include <stdio.h>
#include <stddef.h>

struct point { int x, y; };               /* bu slab'in onbelledigi tek tip */

enum { SLAB_N = 4 };
static struct point slab_obj[SLAB_N];     /* kesilmis nesneler */
static int          slab_next[SLAB_N];    /* indeks olarak serbest liste; -1 = son */
static int          slab_head;            /* ilk serbest nesnenin indeksi */

static void slab_init(void)
{
    for (int i = 0; i < SLAB_N - 1; i++) {
        slab_next[i] = i + 1;
    }
    slab_next[SLAB_N - 1] = -1;
    slab_head = 0;
}

static struct point *slab_get(void)
{
    if (slab_head < 0) {
        return NULL;                      /* slab dolu */
    }
    int i = slab_head;
    slab_head = slab_next[i];             /* pop */
    return &slab_obj[i];
}

static void slab_put(struct point *p)
{
    int i = (int)(p - slab_obj);          /* isaretciden indeksi geri al */
    slab_next[i] = slab_head;             /* push */
    slab_head = i;
}

int main(void)
{
    slab_init();

    struct point *a = slab_get();
    struct point *b = slab_get();
    a->x = 1; a->y = 2;
    b->x = 3; b->y = 4;
    printf("a=(%d,%d) b=(%d,%d)\n", a->x, a->y, b->x, b->y);

    slab_put(b);
    struct point *c = slab_get();          /* b'nin slot'unu yeniden kullanir */
    printf("c reuses b's slot: %s\n", c == b ? "yes" : "no");
    printf("slab caches ONE type; alloc/free are O(1) index ops\n");

    (void)a; (void)c;
    return 0;
}
