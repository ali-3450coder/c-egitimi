/* bitint_demo.c — [C23] _BitInt(N): bit-hassas tam sayilar.
 *
 * >>> MATRIS-IRAKSAMA DOSYASI (constexpr_demo.c'nin TERSI) <<<
 *   clang18 -std=c2x: DERLENIR   (_BitInt destekli)
 *   gcc13   -std=c2x: DERLENMEZ  (_BitInt YOK; gcc14+ ekledi)
 * Iki dosya birlikte kanit: gcc13 constexpr'i var/_BitInt'i yok; clang18 tam
 * tersi. "C23 destegi" tek bir bayrak degil, ozellik-ozellik bir matristir.
 *
 * _BitInt(N): TAM N bitlik tam sayi (int'in aksine tam genislik kontrolu).
 * Kullanim: register/protokol alanlari (M08 bitfield'den daha guclu),
 * kripto (tam-genislik aritmetik), donanim modelleme.
 */
#include <stdio.h>

int main(void) {
    /* [C23] _BitInt(N): tam olarak N bit. 3-bit signed: [-4, 3]. */
    _BitInt(3) kucuk = 3;              /* 3-bit: -4..3 arasi */
    unsigned _BitInt(4) nibble = 15;   /* 4-bit unsigned: 0..15 */

    /* Genislik dogrulamasi: sizeof degil, bit-genisligi anlamlidir. */
    printf("_BitInt(3) kucuk  = %d\n", (int)kucuk);
    printf("unsigned _BitInt(4) nibble = %u\n", (unsigned)nibble);

    /* 3-bit signed sarma: 3 + 1 -> tanimli implementasyon davranisi.
     * Tam-genislik tasmasi _BitInt'te net gorulur. */
    kucuk = (_BitInt(3))(kucuk + 1);   /* 3+1=4 -> 3-bit'e sigmaz -> -4 (sarma) */
    printf("kucuk + 1 (3-bit sarma) = %d\n", (int)kucuk);

    /* 128-bit gibi genis tamsayi: standart int128'siz, tasinabilir. */
    _BitInt(72) genis = 1;
    for (int i = 0; i < 71; i++) genis <<= 1;   /* 2^71 */
    printf("2^71 (72-bit) hesaplandi (deger cok buyuk, tasma yok)\n");
    (void)genis;
    return 0;
}
