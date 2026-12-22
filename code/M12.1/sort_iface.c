/* sort_iface.c — sort_iface.h icin tanimlar. M12.1. */
#include "sort_iface.h"
#include <stdint.h>
#include <stdio.h>

void swap_int(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

bool is_sorted_int(const int *a, size_t n) {
    for (size_t i = 1; i < n; i++)
        if (a[i] < a[i - 1])
            return false;
    return true;
}

void print_int_arr(const int *a, size_t n) {
    for (size_t i = 0; i < n; i++)
        printf("%d%s", a[i], i + 1 < n ? " " : "\n");
    if (n == 0)
        printf("(empty)\n");
}

void rng_seed(rng *r, uint64_t seed) {
    r->state = seed;
}

/* Numerical Recipes / PCG tarzi carpan+artis, tam 64-bit state uzerinde. */
uint64_t rng_next(rng *r) {
    r->state = r->state * 6364136223846793005ULL + 1442695040888963407ULL;
    return r->state;
}

int rng_below(rng *r, int bound) {
    /* bound > 0 olmali; modulo yanliligi bu demolar icin kabul edilebilir. */
    return (int)(rng_next(r) % (uint64_t)bound);
}

void fill_random(int *a, size_t n, rng *r, int bound) {
    for (size_t i = 0; i < n; i++)
        a[i] = rng_below(r, bound);
}
