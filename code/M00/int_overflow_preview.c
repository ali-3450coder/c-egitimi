/* int_overflow_preview.c — NAIF / kasitli olarak bozuk.
 * M00 Bolum 7 onizleme. Isaretli tam sayi tasmasi C'de TANIMSIZ DAVRANISTIR
 * [UB] — "etrafina sarmaz" (wrap). Bu dosya YALNIZCA UBSan'in onu calisma
 * aninda yakalamasi icin vardir. Asla buna guvenen kod yazma. Tam sayi
 * UB'sinin gercek katalogu M02'de. */
#include <stdio.h>
#include <limits.h>

int main(void)
{
    int x = INT_MAX;
    printf("INT_MAX     = %d\n", x);

    /* [UB] isaretli tasma: sonuc standart tarafindan tanimlanmamistir.
     * -fsanitize=undefined ile program burada calisma aninda tuzaga duser. */
    int y = x + 1;
    printf("INT_MAX + 1 = %d  (undefined — do not trust this value)\n", y);
    return 0;
}
