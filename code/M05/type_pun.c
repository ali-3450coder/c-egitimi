/* type_pun.c - bir nesnenin bitlerini baska bir tip olarak okumak. YANLIS
 * yol (float*'i uint32_t*'a cast edip dereference etmek) strict aliasing'i
 * ihlal eder [UB] ve -O2 bunu yanlis derleyebilir. DOGRU yol memcpy'dir;
 * nesne temsilini herhangi bir aliasing varsayimi olmadan kopyalar. M00
 * Bolum 5.3'teki fikrin aynisi. M05 Bolum 4. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(void)
{
    float f = 1.5f;

    /* YANLIS (bunu YAPMA): uint32_t bad = *(uint32_t *)&f;
     * Bu, bir float'i uyumsuz bir pointer tipiyle dereference eder -
     * strict-aliasing UB. Derleyici &f ile uint32_t*'in asla alias
     * olmadigini varsayip yeniden siralayabilir/yanlis derleyebilir. */

    /* DOGRU: memcpy tasinabilir, UB'siz type pun'dur. */
    uint32_t bits;
    memcpy(&bits, &f, sizeof bits);
    printf("float 1.5f bits = 0x%08X  (via memcpy, UB-free)\n", bits);

    /* geri donus (round-trip) kayipsiz oldugunu kanitlar. */
    float g;
    memcpy(&g, &bits, sizeof g);
    printf("round-trip back  = %g\n", (double)g);
    return 0;
}
