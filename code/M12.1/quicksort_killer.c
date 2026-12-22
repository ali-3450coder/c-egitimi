/* quicksort_killer.c — NAIF / GUVENLIK: algoritmik-karmasiklik DoS'u.
 * SABIT son-eleman pivotlu ve uc'un-medyani / rastgelelestirme OLMAYAN naif bir
 * quicksort, girdi zaten sirali oldugunda O(n^2)'ye dususur: her bolme yalnizca
 * bir elemani soyar; boylece ozyineleme n derinliginde olur ve ~n^2/2
 * karsilastirma yapar. Girdi SIRASINI kontrol eden bir saldirgan bunu istedigi
 * an tetikler - M11.2 hash-flooding'in siralama kuzeni (CWE-407). Patlamayi
 * somutlastirmak icin sirali vs rastgele girdide karsilastirma sayisini
 * olceriz. Savunma: uc'un-medyani (quicksort.c) ve introsort (introsort.c). */
#include "sort_iface.h"
#include <stdio.h>
#include <stdlib.h>

/* Naif Lomuto bolme: pivot HER ZAMAN son elemandir. */
static size_t partition_last(int *a, size_t lo, size_t hi, unsigned long *cmps) {
    int pivot = a[hi - 1];
    size_t i = lo;
    for (size_t j = lo; j + 1 < hi; j++) {
        (*cmps)++;
        if (a[j] <= pivot) { swap_int(&a[i], &a[j]); i++; }
    }
    swap_int(&a[i], &a[hi - 1]);
    return i;
}

/* Naif ozyineleme: pivot asla uyarlanmaz, bu yuzden sirali girdi en kotu durum. */
static void naive_qsort(int *a, size_t lo, size_t hi, unsigned long *cmps) {
    if (hi - lo < 2) return;
    size_t p = partition_last(a, lo, hi, cmps);
    naive_qsort(a, lo, p, cmps);
    naive_qsort(a, p + 1, hi, cmps);
}

int main(void) {
    enum { N = 2000 };
    int *sorted = malloc(N * sizeof *sorted);
    int *random = malloc(N * sizeof *random);
    if (!sorted || !random) { free(sorted); free(random); return 1; }

    for (size_t i = 0; i < N; i++) sorted[i] = (int)i;   /* saldirganin girdisi */
    rng r;
    rng_seed(&r, 0xC0FFEEUL);
    fill_random(random, N, &r, 1000000);

    unsigned long c_sorted = 0, c_random = 0;
    naive_qsort(sorted, 0, N, &c_sorted);
    naive_qsort(random, 0, N, &c_random);

    printf("N=%d\n", N);
    printf("sorted-input (attack) cmps=%lu  ~ n^2/2 = %lu\n",
           c_sorted, (unsigned long)N * (N - 1) / 2);
    printf("random-input          cmps=%lu\n", c_random);
    printf("blow-up factor = %.1fx\n", (double)c_sorted / (double)c_random);

    free(sorted);
    free(random);
    return 0;
}
