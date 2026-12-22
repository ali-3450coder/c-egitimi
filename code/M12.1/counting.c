/* counting.c — SAYMA SIRALAMASI (counting sort, production, KARSILASTIRMASIZ).
 * [0, k) araligindaki tam sayilar icin O(n + k)'de calisir. Siralamanin
 * Omega(n log n) alt sinirini ASAR cunku o sinir yalnizca KARSILASTIRMALI
 * siralamalara uygulanir: bu, iki anahtari asla karsilastirmaz, bir sayac
 * dizisine indeksler. Odunlesme, k araligini bilmen ve O(k) bellek odemen
 * gerekmesidir - keyfi 32-bit int'ler (k = 4 milyar) icin ise yaramaz,
 * baytlar/yaslar/kucuk id'ler icin idealdir. M12.1 Bolum 5. */
#include "sort_iface.h"
#include <stdio.h>
#include <stdlib.h>

/* a[0..n)'yi yerinde sirala, degerler [0, k)'de olmali. Kotu aralik ya da
 * OOM'da false doner (production hata yolu). */
bool counting_sort(int *a, size_t n, int k) {
    if (k <= 0) return false;
    size_t kk = (size_t)k;
    size_t *cnt = calloc(kk, sizeof *cnt);   /* sifir-baslatilmis sayaclar */
    if (!cnt) return false;

    for (size_t i = 0; i < n; i++) {
        if (a[i] < 0 || a[i] >= k) { free(cnt); return false; }  /* dogrula */
        cnt[(size_t)a[i]]++;
    }
    size_t idx = 0;
    for (size_t v = 0; v < kk; v++)
        while (cnt[v]-- > 0)
            a[idx++] = (int)v;

    free(cnt);
    return true;
}

int main(void) {
    int v[] = {4, 1, 4, 0, 9, 2, 1, 7, 9, 3, 0, 4};   /* hepsi [0,10)'da */
    size_t n = sizeof v / sizeof v[0];
    if (!counting_sort(v, n, 10)) {
        fprintf(stderr, "counting_sort: bad range or OOM\n");
        return 1;
    }
    printf("sorted=%d result: ", is_sorted_int(v, n));
    print_int_arr(v, n);
    return 0;
}
