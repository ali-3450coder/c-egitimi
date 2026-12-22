/* binsearch_overflow_naive.c — NAIF / UB: bilgisayar biliminin en unlu tek-satir
 * bug'i.
 *   int mid = (lo + hi) / 2;
 * lo + hi, INT_MAX'i astiginda bu ISARETLI TAM SAYI TASMASIDIR - tanimsiz
 * davranis (M02). >1 milyar elemanli bir dizide "bozuk" orta-nokta negatife
 * gider ve arama sinir disi okur. Aritmetigi INT_MAX sinirinda yeniden
 * uretiriz (dev diziye gerek yok); UBSan tasmayi tuzaga dusurur. Cozum
 * mid = lo + (hi - lo) / 2 (binsearch.c). Bu tam bug JDK'nin ikili
 * aramasinda/mergesort'unda ~9 yil yasadi (Bolum 8). 'volatile', derleyicinin
 * degerleri sabit-katlamasini engeller; boylece tasma calisma aninda olur ve
 * sanitizer onu gorebilir. */
#include <limits.h>
#include <stdio.h>

int main(void) {
    volatile int lo = INT_MAX - 2;
    volatile int hi = INT_MAX;

    int broken = (lo + hi) / 2;        /* UB: lo + hi int'i tasar */
    printf("broken mid = %d\n", broken);

    int safe = lo + (hi - lo) / 2;     /* dogru: tasma yok */
    printf("safe   mid = %d\n", safe);
    return 0;
}
