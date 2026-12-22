/* mergesort.c — BIRLESTIRME SIRALAMASI (merge sort, production).
 * KARARLI (stable), garantili O(n log n) karsilastirma, ama O(n) yardimci
 * bellek gerektirir. Bol-ve-yonet: bol, yarilari sirala, birlestir. Birlestirme
 * (merge) butun amactir ve kararli olmasinin sebebidir (esitlikte SOL yaridan
 * aliriz). Kararlilik onemliyken ya da en-kotu-durum suresi sinirli olmali
 * iken tercih edilen algoritmadir (quicksort bunu vaat edemez - bkz.
 * quicksort_killer.c). M12.1 Bolum 5. */
#include "sort_iface.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>   /* SIZE_MAX */

/* Sirali a[lo..mid) ve a[mid..hi)'yi buf uzerinden a'ya birlestir. */
static void merge(int *a, size_t lo, size_t mid, size_t hi, int *buf) {
    size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        /* kesin < => esit olunca once SOL elemani aliriz: KARARLI. */
        if (a[j] < a[i]) buf[k++] = a[j++];
        else             buf[k++] = a[i++];
    }
    while (i < mid) buf[k++] = a[i++];
    while (j < hi)  buf[k++] = a[j++];
    for (size_t t = lo; t < hi; t++) a[t] = buf[t];
}

static void msort(int *a, size_t lo, size_t hi, int *buf) {
    if (hi - lo < 2) return;
    size_t mid = lo + (hi - lo) / 2;   /* tasma-guvenli orta-nokta (M02 koprusu) */
    msort(a, lo, mid, buf);
    msort(a, mid, hi, buf);
    merge(a, lo, mid, hi, buf);
}

/* OOM'da ya da tahsisi tasiracak bir boyutta false doner. */
bool merge_sort(int *a, size_t n) {
    if (n < 2) return true;
    if (n > SIZE_MAX / sizeof(int)) return false;   /* savunmaci (M07 koprusu) */
    int *buf = malloc(n * sizeof *buf);
    if (!buf) return false;
    msort(a, 0, n, buf);
    free(buf);
    return true;
}

int main(void) {
    int v[] = {5, 2, 8, 1, 9, 3, 7, 4, 6, 0};
    size_t n = sizeof v / sizeof v[0];
    if (!merge_sort(v, n)) {
        fprintf(stderr, "merge_sort: out of memory\n");
        return 1;
    }
    printf("sorted=%d result: ", is_sorted_int(v, n));
    print_int_arr(v, n);
    return 0;
}
