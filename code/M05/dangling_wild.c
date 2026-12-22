/* dangling_wild.c - NAIF / UNDEFINED BEHAVIOR [UB]. Dangling (sallanan)
 * bir pointer, omru bitmis bellege isaret eder (burada: free edilmis heap).
 * Okuma UB'dir; degeri deterministik DEGILDIR. Bu dosya yalnizca
 * AddressSanitizer'in use-after-free'yi yakalamasi icin var. Diger bozuk
 * durumlar (NULL deref, ilklenmemis/wild) Bolum 7'de kataloglanir. Bunu ASLA
 * uretime alma. M05 Bolum 7/Bolum 8 (M07/M16.2'de derinlesir). */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *p = malloc(sizeof *p);
    if (p == NULL) {
        return 1;
    }
    *p = 42;
    free(p);                /* p artik SALLANIR: free edilmis bellege isaret eder */

    printf("use-after-free reads: %d\n", *p);   /* [UB] ASan: heap-use-after-free */
    return 0;
}
