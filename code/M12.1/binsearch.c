/* binsearch.c — IKILI ARAMA ve sinir varyantlari (production).
 * SIRALI bir dizide O(log n). Insanlarin surekli karistirdigi uc fonksiyon:
 *   binary_search : v'yi tutan herhangi bir index, ya da yoksa n.
 *   lower_bound   : a[idx] >= v olan ilk index (ekleme noktasi, sirayi korur).
 *   upper_bound   : a[idx] >  v olan ilk index.
 * [lower_bound, upper_bound) tam olarak v'ye esit elemanlarin dizisidir.
 * Her orta-nokta lo + (hi - lo) / 2 kullanir - (lo + hi) / 2 DEGIL, ki o tasar
 * (binsearch_overflow_naive.c, Bolum 8). Bastan sona yari-acik [lo, hi). M12.1 Bolum 5. */
#include "sort_iface.h"
#include <stdio.h>

size_t binary_search(const int *a, size_t n, int v) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] == v) return mid;
        if (a[mid] < v)  lo = mid + 1;
        else             hi = mid;
    }
    return n;   /* bulunamadi */
}

size_t lower_bound(const int *a, size_t n, int v) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] < v) lo = mid + 1;
        else            hi = mid;
    }
    return lo;
}

size_t upper_bound(const int *a, size_t n, int v) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] <= v) lo = mid + 1;
        else             hi = mid;
    }
    return lo;
}

int main(void) {
    /* sirali, sinir varyantlarini calistirmak icin uc adet 7'lik bir dizi. */
    int a[] = {1, 3, 5, 7, 7, 7, 9, 11};
    size_t n = sizeof a / sizeof a[0];

    printf("find 7  -> idx %zu (n=%zu)\n", binary_search(a, n, 7), n);
    printf("find 4  -> idx %zu (== n means absent)\n", binary_search(a, n, 4));
    printf("lower_bound(7) = %zu\n", lower_bound(a, n, 7));
    printf("upper_bound(7) = %zu\n", upper_bound(a, n, 7));
    printf("count of 7     = %zu\n", upper_bound(a, n, 7) - lower_bound(a, n, 7));
    printf("insertion point for 4 = %zu\n", lower_bound(a, n, 4));
    return 0;
}
