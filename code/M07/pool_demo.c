/* pool_demo.c — sabit-boyutlu pool is basinda: tahsis et, free et, free
 * edilen blogun YENIDEN KULLANILDIGINI izle (LIFO), sonra pool'u tuket ve
 * NULL al. Her islem O(1)'dir ve pool asla fragmente olmaz. M07.2 Bolum 5. */
#include <stdio.h>
#include <stdlib.h>
#include "pool.h"

int main(void)
{
    enum { COUNT = 4, BSZ = 32 };
    void *backing = malloc((size_t)COUNT * BSZ);
    if (backing == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    struct pool p;
    if (pool_init(&p, backing, BSZ, COUNT) != 0) {
        free(backing);
        return EXIT_FAILURE;
    }

    void *a = pool_alloc(&p);
    void *b = pool_alloc(&p);
    printf("a, b distinct blocks: %s\n", a != b ? "yes" : "no");

    pool_free(&p, b);                 /* b'yi pool'a geri ver */
    void *c = pool_alloc(&p);         /* LIFO -> b'nin deposunu yeniden kullanmali */
    printf("c reuses freed b:     %s\n", c == b ? "yes" : "no");

    void *d = pool_alloc(&p);         /* 3. canli blok */
    void *e = pool_alloc(&p);         /* 4. canli blok -> pool artik bos */
    void *f = pool_alloc(&p);         /* tukendi */
    printf("pool exhausted -> NULL: %s\n", f == NULL ? "yes" : "no");

    (void)a; (void)c; (void)d; (void)e;
    free(backing);
    return 0;
}
