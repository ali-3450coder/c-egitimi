/* msan_demo.c - MemorySanitizer'in yakaladigi ilklenmemis bellek kullanimi.
 *
 * MSan her bitin "tanimliligini" izler. Ilklenmemis bir deger uzerinde dallanmak
 * (ya da baska sekilde kullanmak) kullanim noktasiyla birlikte raporlanir.
 *
 * [PLATFORM/TOOL] MSan YALNIZCA CLANG icindir (gcc'de MemorySanitizer yok). Sifir
 * yanlis pozitif icin enstrumante bir libc/libc++ ister; bu kendine-yeten stack
 * ornegi icin duz clang yeterlidir.
 * Build: clang -g -O0 -fsanitize=memory msan_demo.c -o msan_demo
 * NAIF: ilklenmemis bir yerel degiskenle hesaplar, sonra onun uzerinde dallanir. */

#include <stdio.h>

int main(void)
{
    int x;                            /* ilklenmemis */
    int y = x * 2;                    /* ilklenmemis degeri yayar */
    if (y > 0)                        /* MSan: use-of-uninitialized-value */
        printf("positive\n");
    else
        printf("non-positive\n");
    return 0;
}
