/* test_memkit.c — memkit allocator'lari icin birim testleri (ctest.h sozlesmesi).
 * Mutlu yollari VE savunmaci reddetmeleri kapsar. `make test` herhangi bir
 * basarisiz assertion'da build'i basarisiz kilar. M19.1 Bolum 6. */
#include "arena.h"
#include "pool.h"
#include "guard.h"
#include "ctest.h"

#include <stdint.h>
#include <string.h>

/* assert'lerde <string.h> donus semantigine bagli kalmamak icin yerel strcmp==0 */
static int ctest_streq_local(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) { a++; b++; }
    return *a == *b;
}

/* ---------------------------- arena testleri ---------------------------- */

static void test_arena_alloc_and_align(void)
{
    unsigned char buf[256];
    struct arena a;
    arena_init(&a, buf, sizeof buf);

    /* Bir hizalama-bozan bayt, sonra 16-hizali bir istek -> donen isaretci
     * garip imlece ragmen 16-hizali olmali. */
    void *one = arena_alloc(&a, 1, 1);
    ASSERT_TRUE(one != NULL);
    void *p = arena_alloc(&a, 32, 16);
    ASSERT_TRUE(p != NULL);
    ASSERT_EQ_INT((uintptr_t)p % 16, 0);
    ASSERT_TRUE(arena_used(&a) >= 33);
}

static void test_arena_exhaustion(void)
{
    unsigned char buf[64];
    struct arena a;
    arena_init(&a, buf, sizeof buf);
    ASSERT_TRUE(arena_alloc(&a, 64, 1) != NULL);   /* tam olarak doldurur */
    ASSERT_TRUE(arena_alloc(&a, 1, 1) == NULL);    /* artik bos */
}

static void test_arena_mark_rewind(void)
{
    unsigned char buf[128];
    struct arena a;
    arena_init(&a, buf, sizeof buf);

    arena_alloc(&a, 16, 1);
    arena_marker m = arena_mark(&a);
    size_t before = arena_used(&a);
    arena_alloc(&a, 32, 1);
    ASSERT_TRUE(arena_used(&a) > before);
    arena_rewind(&a, m);                            /* 32 bayti free et */
    ASSERT_EQ_INT(arena_used(&a), (long)before);
}

static void test_arena_calloc_zeroed_and_overflow(void)
{
    unsigned char buf[128];
    struct arena a;
    arena_init(&a, buf, sizeof buf);

    unsigned char *z = arena_calloc(&a, 8, 4, 8);
    ASSERT_TRUE(z != NULL);
    int all_zero = 1;
    for (size_t i = 0; i < 32; i++) {
        if (z[i] != 0) { all_zero = 0; }
    }
    ASSERT_TRUE(all_zero);

    /* tasan count*size sarilmadan reddedilmeli */
    ASSERT_TRUE(arena_calloc(&a, ((size_t)1 << 62) + 3, sizeof(int), 8) == NULL);
}

/* ----------------------------- pool testleri ---------------------------- */

static void test_pool_alloc_free_counts(void)
{
    unsigned char buf[4 * 32];
    struct pool p;
    ASSERT_EQ_INT(pool_init(&p, buf, 32, 4), 0);
    ASSERT_EQ_INT(pool_available(&p), 4);

    void *a = pool_alloc(&p);
    void *b = pool_alloc(&p);
    ASSERT_TRUE(a != NULL && b != NULL);
    ASSERT_EQ_INT(pool_in_use(&p), 2);
    ASSERT_EQ_INT(pool_free(&p, a), 0);
    ASSERT_EQ_INT(pool_in_use(&p), 1);
    ASSERT_EQ_INT(pool_free(&p, b), 0);
    ASSERT_EQ_INT(pool_available(&p), 4);
}

static void test_pool_exhaustion(void)
{
    unsigned char buf[2 * 32];
    struct pool p;
    pool_init(&p, buf, 32, 2);
    ASSERT_TRUE(pool_alloc(&p) != NULL);
    ASSERT_TRUE(pool_alloc(&p) != NULL);
    ASSERT_TRUE(pool_alloc(&p) == NULL);            /* tukendi */
}

static void test_pool_rejects_foreign_pointer(void)
{
    unsigned char buf[4 * 32];
    struct pool p;
    pool_init(&p, buf, 32, 4);

    int stack_object = 0;
    ASSERT_EQ_INT(pool_free(&p, &stack_object), -1);   /* bu pool'dan degil */
    ASSERT_EQ_INT(pool_free(&p, NULL), -1);

    void *blk = pool_alloc(&p);
    ASSERT_EQ_INT(pool_free(&p, (unsigned char *)blk + 4), -1); /* hizasiz */
    ASSERT_EQ_INT(pool_free(&p, blk), 0);              /* gercek isaretci sorunsuz */
}

/* ----------------------------- guard testleri --------------------------- */

static void test_guard_alloc_use_free(void)
{
    char *p = guard_alloc(16);
    ASSERT_TRUE(p != NULL);
    memcpy(p, "hello", 6);
    ASSERT_TRUE(ctest_streq_local(p, "hello"));
    guard_free(p);                                   /* temiz: abort yok */
    guard_free(NULL);                                /* no-op */
    ctest_pass++;                                    /* buraya ulasti: guard'lar tuttu */
}

static void test_guard_array_overflow_rejected(void)
{
    void *p = guard_alloc_array(((size_t)1 << 62) + 3, sizeof(int));
    ASSERT_TRUE(p == NULL);
}

int main(void)
{
    RUN_TEST(test_arena_alloc_and_align);
    RUN_TEST(test_arena_exhaustion);
    RUN_TEST(test_arena_mark_rewind);
    RUN_TEST(test_arena_calloc_zeroed_and_overflow);
    RUN_TEST(test_pool_alloc_free_counts);
    RUN_TEST(test_pool_exhaustion);
    RUN_TEST(test_pool_rejects_foreign_pointer);
    RUN_TEST(test_guard_alloc_use_free);
    RUN_TEST(test_guard_array_overflow_rejected);
    return CTEST_REPORT();
}
