/* heap_addresses.c — glibc'nin chunk yerlesimini DISARIDAN gozlemle. Birkac
 * kucuk blok tahsis edip ardisik payload'lar arasindaki bayt mesafesini
 * yazdiririz. glibc x86-64'te en kucuk kullanilabilir chunk 24/32 bayttir ve
 * payload'lar 16-bayt hizalidir; bu yuzden ufak istekler istenenden daha
 * uzakta durur - o bosluk chunk metadata + hizalama padding'idir. Mutlak
 * adresler her calismada degisir (ASLR); dersi DELTA tasir. M07.1 Bolum 3/Bolum 9. */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

int main(void)
{
    enum { N = 4 };
    void *p[N];

    for (int i = 0; i < N; i++) {
        p[i] = malloc(8);            /* her birinden yalnizca 8 bayt iste */
        if (p[i] == NULL) {
            perror("malloc");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < N; i++) {
        printf("p[%d] = %p   addr %% 16 = %ld\n",
               i, p[i], (long)((uintptr_t)p[i] % 16));
    }
    for (int i = 1; i < N; i++) {
        ptrdiff_t d = (char *)p[i] - (char *)p[i - 1];
        printf("delta p[%d]-p[%d] = %td bytes (asked 8)\n", i, i - 1, d);
    }

    for (int i = 0; i < N; i++) {
        free(p[i]);
    }
    return 0;
}
