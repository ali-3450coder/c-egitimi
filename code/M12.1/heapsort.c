/* heapsort.c — YIGIN SIRALAMASI (heapsort, production).
 * Yerinde bir MAX-heap kur, sonra tekrar tekrar koku (maksimum) siralanmamis
 * bolgenin sonuna takas et ve asagi sizdir (sift down). Yerinde (O(1) ek) ve
 * GARANTILI O(n log n) - onu karesel yapan hicbir girdi yoktur. Bu garanti,
 * introsort'un quicksort cok derine ozyinelediginde heapsort'a geri
 * donmesinin sebebidir (solutions/introsort.c). Dizi heap yerlesimi M11.1
 * Bolum 5; simdi bir max-heap oldugundan sirali cikti artan gelir. M12.1 Bolum 5. */
#include "sort_iface.h"
#include <stdio.h>

/* a[0..n) icinde 'start'taki max-heap ozelligini geri getir. */
static void sift_down(int *a, size_t start, size_t n, unsigned long *cmps) {
    size_t root = start;
    for (;;) {
        size_t child = 2 * root + 1;
        if (child >= n) break;
        if (child + 1 < n) {                 /* daha buyuk cocugu sec */
            (*cmps)++;
            if (a[child + 1] > a[child]) child++;
        }
        (*cmps)++;
        if (a[root] >= a[child]) break;      /* heap ozelligi zaten gecerli */
        swap_int(&a[root], &a[child]);
        root = child;
    }
}

void heap_sort(int *a, size_t n, unsigned long *cmps) {
    if (n < 2) return;
    /* Floyd build-heap, O(n): her ic dugumu asagidan yukariya sizdir. */
    size_t i = n / 2;
    while (i-- > 0) sift_down(a, i, n, cmps);
    /* Sirala: heap'i kucult, cikarilan her maksimumu son slotuna tasi. */
    size_t end = n;
    while (end-- > 1) {
        swap_int(&a[0], &a[end]);
        sift_down(a, 0, end, cmps);
    }
}

int main(void) {
    int v[] = {5, 2, 8, 1, 9, 3, 7, 4, 6, 0};
    size_t n = sizeof v / sizeof v[0];
    unsigned long cmps = 0;
    heap_sort(v, n, &cmps);
    printf("cmps=%lu sorted=%d result: ", cmps, is_sorted_int(v, n));
    print_int_arr(v, n);
    return 0;
}
