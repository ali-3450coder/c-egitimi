/* quicksort.c — QUICKSORT (production seviyesi, sertlestirilmis).
 * Ortalama O(n log n), yerinde, cache-dostu - pratikte en hizli karsilastirmali
 * siralama. Iki sertlestirme onu kullanilabilir kilar:
 *   1. UC'UN-MEDYANI (median-of-three) pivot: naif son-eleman pivotunun dustugu
 *      sirali/ters girdideki O(n^2) tuzagindan kacinir (bkz. quicksort_killer.c).
 *   2. DAHA BUYUK yariya TAIL-RECURSION + iterasyon: cagri yiginini O(n) yerine
 *      O(log n) ile sinirlar (M04 TCO koprusu), stack overflow'u onler.
 * Yine de kesin bir garanti DEGILDIR - kararli bir saldirgan herhangi bir sabit
 * pivot kuralini yenebilir. Gercek cozum introsort'tur (solutions/introsort.c).
 * M12.1 Bolum 5. */
#include "sort_iface.h"
#include <stdio.h>

/* {a[lo], a[mid], a[hi-1]}'nin medyanini hi-1 index'ine (pivot slotu) koy. */
static void move_median_to_end(int *a, size_t lo, size_t hi) {
    size_t mid = lo + (hi - lo) / 2;
    size_t last = hi - 1;
    if (a[lo]  > a[mid])  swap_int(&a[lo],  &a[mid]);
    if (a[lo]  > a[last]) swap_int(&a[lo],  &a[last]);
    if (a[mid] > a[last]) swap_int(&a[mid], &a[last]);
    /* simdi a[lo] <= a[mid] <= a[last]; medyan a[mid] -> pivota tasi. */
    swap_int(&a[mid], &a[last]);
}

/* a[lo..hi) uzerinde Lomuto bolme; pivot a[hi-1]. Pivotun son index'ini doner.
 * Karsilastirmalari *cmps ile sayar. */
static size_t partition_lomuto(int *a, size_t lo, size_t hi, unsigned long *cmps) {
    int pivot = a[hi - 1];
    size_t i = lo;                      /* degismezlik: a[lo..i) <= pivot */
    for (size_t j = lo; j + 1 < hi; j++) {
        (*cmps)++;
        if (a[j] <= pivot) {
            swap_int(&a[i], &a[j]);
            i++;
        }
    }
    swap_int(&a[i], &a[hi - 1]);        /* pivotu sinira birak */
    return i;
}

static void qsort_rec(int *a, size_t lo, size_t hi, unsigned long *cmps) {
    while (hi - lo > 1) {
        move_median_to_end(a, lo, hi);
        size_t p = partition_lomuto(a, lo, hi, cmps);
        /* KUCUK yariya ozyinele, buyugunde dongu: O(log n) stack. */
        if (p - lo < hi - (p + 1)) {
            qsort_rec(a, lo, p, cmps);
            lo = p + 1;
        } else {
            qsort_rec(a, p + 1, hi, cmps);
            hi = p;
        }
    }
}

void quick_sort(int *a, size_t n, unsigned long *cmps) {
    qsort_rec(a, 0, n, cmps);
}

int main(void) {
    int v[] = {5, 2, 8, 1, 9, 3, 7, 4, 6, 0};
    size_t n = sizeof v / sizeof v[0];
    unsigned long cmps = 0;
    quick_sort(v, n, &cmps);
    printf("cmps=%lu sorted=%d result: ", cmps, is_sorted_int(v, n));
    print_int_arr(v, n);
    return 0;
}
