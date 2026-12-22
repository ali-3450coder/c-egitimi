/* vla_danger.c - Variable-Length Arrays [C99] (degisken-uzunluklu diziler):
 * boyut calisma anindaki bir degerden gelir ve depolama STACK uzerindedir.
 * Kucuk VLA'lar sorun degildir, ama buyuk veya saldirgan-kontrollu bir boyut
 * stack frame'i sessizce buyutur ve stack'i tuketebilir (stack-clash, M16).
 * C11 VLA'lari OPSIYONEL yapti ve bircok kodbase onlari -Wvla ile yasaklar.
 * Sabit bir ust sinir veya malloc tercih et (M07). M06 Bolum 4. */
#include <stdio.h>
#include <stddef.h>

static long sum_vla(size_t n)
{
    int v[n];                         /* [C99] VLA: boyut calisma aninda bilinir */
    for (size_t i = 0; i < n; i++) {
        v[i] = (int)i;
    }
    long s = 0;
    for (size_t i = 0; i < n; i++) {
        s += v[i];
    }
    return s;
}

int main(void)
{
    /* Kucuk, sinirli boyut -> guvenli. sum_vla(SIZE_MAX) gibi bir deger
     * stack'i gigabaytlarca buyutmeye calisirdi -> crash / stack-clash. */
    printf("sum_vla(5) = %ld  (0+1+2+3+4)\n", sum_vla(5));
    return 0;
}
