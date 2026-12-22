/* realloc_pitfall.c — iki realloc tuzagi, ikisi de production'da onemli.
 * TUZAK A: 'p = realloc(p, n)', realloc NULL dondugunde orijinal blogu
 *          sizdirir cunku p (tek erisim) ezilir.
 * TUZAK B: realloc blogu TASIYABILIR (relocate); eski bloga kaydedilmis
 *          herhangi bir isaretci/adres sonrasinda dangling olur. Her seyi
 *          donen tabandan (base) yeniden turet. M07.1 Bolum 5/Bolum 7. */
#include <stdio.h>
#include <stdlib.h>

/* NAIF: hata halinde sizdirir. Yalnizca karsilastirma icin - asla boyle yazma. */
static int *grow_naive(int *p, size_t n)
{
    p = realloc(p, n * sizeof *p);   /* NULL ise: eski blok sizar */
    return p;
}

/* Production: gecici isaretci; orijinal blok basarisiz realloc'u atlatir. */
static int *grow_safe(int *p, size_t n, int *ok)
{
    int *tmp = realloc(p, n * sizeof *p);
    if (tmp == NULL) {
        *ok = 0;
        return p;                    /* cagiran hala eski bloga sahiptir */
    }
    *ok = 1;
    return tmp;
}

int main(void)
{
    int *a = malloc(2 * sizeof *a);
    if (a == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    a[0] = 10;
    a[1] = 20;

    int *old = a;                    /* TUZAK B'yi gostermek icin tabani sakla */
    int ok;
    a = grow_safe(a, 64, &ok);       /* buyuk buyume -> blok muhtemelen tasinir */
    if (!ok) {
        perror("realloc");
        free(a);
        return EXIT_FAILURE;
    }

    /* TUZAK B: 'old' artik dangling olabilir. Adresleri karsilastiririz ama
     * 'old'u dereference ETMEYIZ; *old okumak use-after-realloc [UB] olurdu. */
    printf("block moved = %s\n", (old != a) ? "yes" : "no");
    a[2] = 30;
    printf("a[0..2] = %d %d %d\n", a[0], a[1], a[2]);

    (void)grow_naive;                /* karsilastirma fonksiyonuna referansi koru */
    free(a);
    return 0;
}
