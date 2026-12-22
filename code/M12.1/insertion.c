/* insertion.c — EKLEME SIRALAMASI (insertion sort, production).
 * Kararli (stable), yerinde (in-place), O(1) ek bellek. En kotu/ortalama
 * O(n^2), ama UYARLAMALI (adaptive): zaten-sirali girdide O(n), cunku ic dongu
 * hemen kirilir. Bu uyarlama, tam da introsort'un (solutions/introsort.c)
 * kucuk/neredeyse-sirali alt-araliklari ekleme siralamasiyla bitirmesinin
 * sebebidir. M12.1 Bolum 5. */
#include "sort_iface.h"
#include <stdio.h>

/* a[0..n)'yi artan sirala. cmps != NULL ise, anahtar karsilastirma sayisini
 * biriktir; boylece demo uyarlamali en-iyi durumu ampirik gosterebilir. */
void insertion_sort(int *a, size_t n, unsigned long *cmps) {
    for (size_t i = 1; i < n; i++) {
        int key = a[i];
        size_t j = i;
        while (j > 0) {
            if (cmps) (*cmps)++;
            if (a[j - 1] <= key) break;   /* <= esit anahtarlari sirada tutar: kararli */
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

int main(void) {
    int already[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int shuffled[] = {5, 2, 8, 1, 9, 3, 7, 4};
    size_t na = sizeof already  / sizeof already[0];
    size_t ns = sizeof shuffled / sizeof shuffled[0];

    unsigned long ca = 0, cs = 0;
    insertion_sort(already,  na, &ca);
    insertion_sort(shuffled, ns, &cs);

    printf("sorted-input   cmps=%lu sorted=%d\n", ca, is_sorted_int(already, na));
    printf("shuffled-input cmps=%lu sorted=%d\n", cs, is_sorted_int(shuffled, ns));
    printf("result: ");
    print_int_arr(shuffled, ns);
    return 0;
}
