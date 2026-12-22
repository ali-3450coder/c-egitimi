/* conversion_traps.c - degerleri sessizce bozan daraltma (narrowing) ve
 * kirpma (truncation). Buradaki tum donusumler ACIKtir (-Wconversion altinda
 * temiz); gercek koddaki tehlike bunlarin tam olarak ORTUK halleridir.
 * M02 Bolum 5/Bolum 7. */
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    /* Daraltma: 300 8 bit'e sigmaz -> 300 mod 256 = 44. */
    int big = 300;
    uint8_t narrowed = (uint8_t)big;
    printf("(uint8_t)300 = %u   (300 mod 256)\n", (unsigned)narrowed);

    /* float/double -> int sifira dogru KIRPAR; yuvarlamaz. */
    double x = 3.99;
    printf("(int)3.99 = %d   (truncation toward zero, not rounding)\n",
           (int)x);
    printf("(int)-3.99 = %d  (toward zero, so -3 not -4)\n",
           (int)(-x));

    /* Unsigned cikarma alt-tasmasi (underflow) - klasik uzunluk/sinir hatasi. */
    size_t have = 5;
    size_t want = 10;
    printf("have - want = %zu   (underflow; a '< 0' check can never fire)\n",
           have - want);
    return 0;
}
