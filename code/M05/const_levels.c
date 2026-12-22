/* const_levels.c - pointer'larda const niteleyicisi, SAGDAN SOLA okunur.
 * Dort yazim bicimi, uc ayri anlam. Bu dosya GECERLI islemleri gosterir;
 * const_violation_naive.c her bicimin neyi yasakladigini gosterir.
 * M05 Bolum 4. */
#include <stdio.h>

int main(void)
{
    int a = 1, b = 2;

    /* (1) const int *p  ==  int const *p : const int'e pointer.
     *     *p'ye YAZILAMAZ; p yeniden yonlendirilebilir. */
    const int *p1 = &a;
    p1 = &b;                /* OK: yeniden yonlendir */
    printf("p1 -> %d   (repointed; *p1 is read-only)\n", *p1);

    /* (2) int * const p : int'e const pointer.
     *     *p'ye YAZILABILIR; p yeniden yonlendirilemez. */
    int * const p2 = &a;
    *p2 = 10;               /* OK: uzerinden yaz */
    printf("*p2 = %d   (a is now %d; p2 is locked to &a)\n", *p2, a);

    /* (3) const int * const p : const int'e const pointer.
     *     Ne yazilabilir ne de yeniden yonlendirilebilir. */
    const int * const p3 = &a;
    printf("p3 -> %d   (fully read-only)\n", *p3);

    return 0;
}
