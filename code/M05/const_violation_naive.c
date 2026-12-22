/* const_violation_naive.c - NAIF. Kasitli olarak DERLENMEZ: isaretli her
 * satir bir const katmanini ihlal eder. Gercek tanilari yakalamak icin
 * derlendi (BEKLENEN FAIL). const seni derleme zamaninda boyle korur.
 * M05 Bolum 4/Bolum 7. */
#include <stdio.h>

int main(void)
{
    int a = 1, b = 2;

    const int *p1 = &a;
    *p1 = 5;                /* HATA: salt-okunur konum *p1'e atama */

    int * const p2 = &a;
    p2 = &b;                /* HATA: salt-okunur degisken p2'ye atama */

    (void)b;
    printf("unreachable: %d %d\n", *p1, *p2);
    return 0;
}
