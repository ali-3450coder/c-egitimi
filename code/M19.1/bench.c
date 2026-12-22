/* bench.c — gercek zamanlama: cok sayida kucuk, ayni-boyutlu tahsis icin
 * malloc/free vs arena vs pool. Bu, amaca-ozel bir allocator'in dogru is
 * yukunde NEDEN kazandiginin Bolum 9 kanitidir. Sayilar gercek bir calistirma ile
 * yazdirilir (asla varsayilmaz); bir volatile sink dead-store elimination'i yener
 * (M17.2 Bolum 7.6). [PLATFORM: hosted ISO C17] */
#include "arena.h"
#include "pool.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK     32u
#define N_OPS     5000000u        /* allocator basi tahsis islemi          */
#define ARENA_CAP (1u << 20)      /* 1 MiB bolge, dolunca reset            */
#define POOL_BLKS 1024u

static volatile unsigned char g_sink;   /* yazmalari gozlenebilir tut */

static double seconds_since(clock_t start)
{
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

/* Ilk bayta dokun ki tahsis optimize edilip elenmesin. */
static void touch(void *p)
{
    if (p != NULL) {
        *(unsigned char *)p = (unsigned char)(g_sink + 1u);
        g_sink = *(unsigned char *)p;
    }
}

static double bench_malloc(void)
{
    clock_t t = clock();
    for (unsigned i = 0; i < N_OPS; i++) {
        void *p = malloc(BLOCK);
        touch(p);
        free(p);
    }
    return seconds_since(t);
}

static double bench_arena(void)
{
    unsigned char *region = malloc(ARENA_CAP);
    if (region == NULL) { return -1.0; }
    struct arena a;
    arena_init(&a, region, ARENA_CAP);

    clock_t t = clock();
    for (unsigned i = 0; i < N_OPS; i++) {
        void *p = arena_alloc(&a, BLOCK, 8);
        if (p == NULL) {                 /* bolge dolu: toplu geri al, O(1) */
            arena_reset(&a);
            p = arena_alloc(&a, BLOCK, 8);
        }
        touch(p);
    }
    double dt = seconds_since(t);
    free(region);
    return dt;
}

static double bench_pool(void)
{
    unsigned char *region = malloc((size_t)POOL_BLKS * BLOCK);
    if (region == NULL) { return -1.0; }
    struct pool p;
    pool_init(&p, region, BLOCK, POOL_BLKS);

    clock_t t = clock();
    for (unsigned i = 0; i < N_OPS; i++) {
        void *b = pool_alloc(&p);
        touch(b);
        pool_free(&p, b);                /* alloc+free calkantisi, her biri O(1) */
    }
    double dt = seconds_since(t);
    free(region);
    return dt;
}

int main(void)
{
    double m = bench_malloc();
    double a = bench_arena();
    double p = bench_pool();

    printf("ops per allocator : %u  (block=%u bytes)\n", N_OPS, BLOCK);
    printf("malloc/free       : %.3f s\n", m);
    printf("arena bump        : %.3f s  (%.2fx vs malloc)\n", a, m / a);
    printf("pool alloc/free   : %.3f s  (%.2fx vs malloc)\n", p, m / p);
    return 0;
}
