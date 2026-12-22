/* bubble_naive.c — KABARCIK SIRALAMASI (bubble sort) — NAIF / YALNIZCA OGRETIM.
 * Bunu urune GONDERME. Dogrudur ama patolojik olarak savurgandir: neredeyse-
 * sirali bir dizide bile O(n^2) karsilastirma, ve veriyi ekleme siralamasindan
 * cok daha fazla TASIR. Yalnizca ekleme siralamasinin uyarlamasiyla (insertion.c)
 * zitlik olustursun ve O(n log n) siralamalarin neden icat edilmesi gerektigini
 * motive etsin diye gosterildi. M12.1 Bolum 5/Bolum 7. */
#include "sort_iface.h"
#include <stdio.h>

/* Duz kabarcik siralamasi. Karsilastirma ve takas sayilarini out-param ile doner. */
static void bubble_sort_naive(int *a, size_t n,
                              unsigned long *cmps, unsigned long *swaps) {
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j + 1 < n; j++) {   /* erken-cikis bayragi yok: naif */
            (*cmps)++;
            if (a[j] > a[j + 1]) {
                swap_int(&a[j], &a[j + 1]);
                (*swaps)++;
            }
        }
    }
}

int main(void) {
    int already[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int shuffled[] = {5, 2, 8, 1, 9, 3, 7, 4};
    size_t na = sizeof already  / sizeof already[0];
    size_t ns = sizeof shuffled / sizeof shuffled[0];

    unsigned long ca = 0, sa = 0, cs = 0, ss = 0;
    bubble_sort_naive(already,  na, &ca, &sa);
    bubble_sort_naive(shuffled, ns, &cs, &ss);

    /* Not: ZATEN-sirali dizi bile ekleme siralamasinin O(n)'inin aksine tam
     * O(n^2) karsilastirmaya mal olur. Ifsa edilen naiflik budur. */
    printf("sorted-input   cmps=%lu swaps=%lu\n", ca, sa);
    printf("shuffled-input cmps=%lu swaps=%lu sorted=%d\n",
           cs, ss, is_sorted_int(shuffled, ns));
    return 0;
}
