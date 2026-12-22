/* stdlib_qsort.c — KUTUPHANE siralamasi/aramasi: qsort() ve bsearch().
 * Ikisi de bir KARSILASTIRICI (comparator) fonksiyon isaretcisi alir (M04
 * callback'leri); tek bir kutuphane rutininin her tipi siralamasinin yolu
 * budur. Burada iki production kurali gosterildi:
 *   1. Karsilastirici <0 / 0 / >0 dondurmeli - (a>b)-(a<b) yaz, asla a-b degil
 *      (a-b buyuk/negatif int'lerde tasar: UB ve yanlis sira).
 *   2. qsort'un kararli oldugu GARANTI DEGILDIR (ISO 7.24.5.2 esit elemanlarin
 *      sirasini unspecified birakir). Kararlilik lazimsa? mergesort.c kullan.
 *      M12.1 Bolum 4/Bolum 5. */
#include <stdio.h>
#include <stdlib.h>

/* Artan int sirasi icin tasma-guvenli uc-yollu karsilastirici. */
static int cmp_int_asc(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    return (a > b) - (a < b);
}

int main(void) {
    int v[] = {5, -2147483648, 8, 1, 9, 3, 2147483647, 4};
    size_t n = sizeof v / sizeof v[0];

    qsort(v, n, sizeof v[0], cmp_int_asc);

    printf("sorted: ");
    for (size_t i = 0; i < n; i++)
        printf("%d%s", v[i], i + 1 < n ? " " : "\n");

    int key = 9;
    int *hit = bsearch(&key, v, n, sizeof v[0], cmp_int_asc);
    if (hit)
        printf("bsearch(9) found at index %td\n", hit - v);
    else
        printf("bsearch(9) not found\n");

    key = 6;
    hit = bsearch(&key, v, n, sizeof v[0], cmp_int_asc);
    printf("bsearch(6) -> %s\n", hit ? "found" : "absent (correct)");
    return 0;
}
