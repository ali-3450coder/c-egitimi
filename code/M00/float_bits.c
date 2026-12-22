/* float_bits.c — IEEE-754 tek-hassasiyetli (single) float'i parcalarina ayirir.
 * M00 Bolum 3/Bolum 5. Bir float bir "gercek sayi" degildir; isaret + kaydirilmis
 * ussel (biased exponent) + mantissa'nin 32 bite paketlenmis, sonlu
 * hassasiyetli halidir. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(void)
{
    float f = 0.15625f;     /* = 1.01b x 2^-3, tam olarak temsil edilebilir */

    /* memcpy, bir float'in bitlerini okumanin UB'siz tek yoludur. float'i
     * (uint32_t*) uzerinden aliaslamak strict aliasing'i bozar [UB]. */
    uint32_t bits;
    memcpy(&bits, &f, sizeof bits);

    uint32_t sign     = (bits >> 31) & 0x1u;
    uint32_t exponent = (bits >> 23) & 0xFFu;
    uint32_t mantissa =  bits        & 0x7FFFFFu;

    printf("f        = %g\n", (double)f);
    printf("raw bits = 0x%08X\n", bits);
    printf("sign=%u  exponent=%u (biased, real=%d)  mantissa=0x%06X\n",
           sign, exponent, (int)exponent - 127, mantissa);

    /* Klasik yuvarlama surprizi: 0.1 ve 0.2 ikili tabanda tam olarak temsil
     * edilemez, bu yuzden toplamlari tam olarak 0.3 degildir. Kayan nokta
     * esitliginin (==) neden neredeyse her zaman bir hata oldugunun sebebi
     * budur. */
    double a = 0.1 + 0.2;
    printf("0.1 + 0.2 = %.17f\n", a);
    printf("0.1 + 0.2 == 0.3 ? %s\n", (a == 0.3) ? "true" : "false");
    return 0;
}
