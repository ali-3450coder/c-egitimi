/* arena_demo.c — TEK bir malloc'tan sunulan cok sayida ufak, farkli-tipli
 * tahsis; her biri dogru hizalanmis, sonra tek bir O(1) reset ile geri
 * alinir. Arena'nin butun deger onerisi budur: toplu yasam suresi (batch
 * lifetime), nesne-basi free yok, fragmentasyon yok. M07.2 Bolum 5. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "arena.h"

int main(void)
{
    size_t cap = 1024;
    void *backing = malloc(cap);          /* TEK malloc */
    if (backing == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    struct arena a;
    arena_init(&a, backing, cap);

    int    *x = arena_alloc(&a, sizeof *x, _Alignof(int));
    char   *s = arena_alloc(&a, 16, 1);
    double *d = arena_alloc(&a, sizeof *d, _Alignof(double));
    if (x == NULL || s == NULL || d == NULL) {
        free(backing);
        return EXIT_FAILURE;
    }

    *x = 42;
    snprintf(s, 16, "hi arena");
    *d = 3.14;

    printf("x=%d s=%s d=%.2f used=%zu\n", *x, s, *d, a.used);
    printf("int aligned: %s   double aligned: %s\n",
           ((uintptr_t)x % _Alignof(int))    == 0 ? "yes" : "no",
           ((uintptr_t)d % _Alignof(double)) == 0 ? "yes" : "no");

    arena_reset(&a);                      /* x, s, d'nin O(1) toplu free'si */
    int *y = arena_alloc(&a, sizeof *y, _Alignof(int));
    printf("after reset, y reuses base: %s (used=%zu)\n",
           (void *)y == backing ? "yes" : "no", a.used);

    free(backing);                        /* TEK free */
    return 0;
}
