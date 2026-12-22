/* arena_str.c — Sv4 cozumu: arena-destekli bir string olusturucu (string builder).
 *
 * Arena'nin (M19.1) gercekci bir kullanimi: bir faz boyunca cok sayida kucuk
 * string'i ekleme-basi malloc/realloc OLMADAN olustur, sonra hepsini tek bir
 * arena_reset() ile dusur. Derleyicilerin/parser'larin faz-basi string scratch'ini
 * yonetme yolu tam olarak budur (M12.4 lexer koprusu). Kendi kendine yeter:
 * standalone derlensin diye arena'yi ic-icine gomer (vendor).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            arena_str.c -o arena_str        (ASan/UBSan/valgrind altinda temiz) */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* ---- minimal arena (code/M19.1/arena.c ile ayni cekirdek) ---- */
struct arena {
    unsigned char *base;
    size_t         cap;
    size_t         used;
};

static void arena_init(struct arena *a, void *buf, size_t cap)
{
    a->base = buf;
    a->cap  = cap;
    a->used = 0;
}

static void *arena_alloc(struct arena *a, size_t size, size_t align)
{
    uintptr_t curr    = (uintptr_t)(a->base + a->used);
    uintptr_t aligned = (curr + (align - 1)) & ~(uintptr_t)(align - 1);
    size_t    pad     = (size_t)(aligned - curr);
    if (pad > a->cap - a->used || size > a->cap - a->used - pad) {
        return NULL;
    }
    a->used += pad + size;
    return (void *)aligned;
}

static void arena_reset(struct arena *a) { a->used = 0; }

/* ---- arena uzerine string olusturucu ---- */

/* Bir C string'ini arena'ya kopyala. Arena doluysa NULL doner. */
static char *arena_strdup(struct arena *a, const char *s)
{
    size_t len = strlen(s) + 1;                 /* NUL dahil */
    char  *dst = arena_alloc(a, len, 1);
    if (dst != NULL) {
        memcpy(dst, s, len);
    }
    return dst;
}

/* Iki string'i taze bir arena tahsisine birlestir. */
static char *arena_strcat(struct arena *a, const char *x, const char *y)
{
    size_t lx = strlen(x);
    size_t ly = strlen(y);
    char  *dst = arena_alloc(a, lx + ly + 1, 1);
    if (dst == NULL) {
        return NULL;
    }
    memcpy(dst, x, lx);
    memcpy(dst + lx, y, ly + 1);                /* y'nin NUL'unu da kopyala */
    return dst;
}

int main(void)
{
    unsigned char backing[512];
    struct arena a;
    arena_init(&a, backing, sizeof backing);

    /* Faz 1: birkac string olustur, ortada hic malloc yok. */
    const char *words[] = { "memkit", "arena", "string", "builder" };
    char *joined = arena_strdup(&a, words[0]);
    for (size_t i = 1; i < sizeof words / sizeof words[0]; i++) {
        char *withsep = arena_strcat(&a, joined, "-");
        joined = arena_strcat(&a, withsep, words[i]);
    }
    printf("built: \"%s\"  (arena used=%zu bytes, 0 mallocs)\n", joined, a.used);

    /* Faz 2: faz 1'deki her sey scratch -> O(1)'de geri al. */
    arena_reset(&a);
    printf("after reset: used=%zu bytes\n", a.used);
    return 0;
}
