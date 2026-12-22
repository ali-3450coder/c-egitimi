/* overflow_naive.c — NAIF: denetimsiz tam sayi tasmasi.
 *
 * BU KOD KASITLI HATALIDIR. ckdint_guard.c'nin NEDEN gerektigini gosterir.
 * Derleme: -std=c2x. UBSan ile calistirilinca SIGNED tasma yakalanir.
 *
 * Iki hata sinifi:
 *  1) signed int tasmasi -> UNDEFINED BEHAVIOR (M02). UBSan trap eder.
 *  2) unsigned tasmasi    -> TANIMLI (sarar). UBSan YAKALAMAZ -> daha sinsi;
 *     kucuk buffer tahsisine yol acar (M16.2 int-overflow -> heap-overflow).
 */
#include <stdio.h>
#include <stdint.h>

int main(void) {
    /* 1) Signed tasma = UB. UBSan '-fsanitize=undefined' ile trap eder. */
    int a = 2147483647;          /* INT_MAX */
    int b = a + 1;               /* UB: overflow */
    printf("signed: INT_MAX + 1 = %d (UB; UBSan olmadan cop deger)\n", b);

    /* 2) Unsigned tasma = TANIMLI sarma. Sanitizer sessiz kalir.
     * "eleman sayisi * eleman boyutu" hesabi boyle sessizce kucuk cikar. */
    size_t adet = SIZE_MAX;      /* kotu niyetli/bozuk girdi */
    size_t boyut = 4;
    size_t toplam = adet * boyut;/* sarar: SIZE_MAX*4 mod 2^64 = kucuk sayi */
    printf("unsigned: SIZE_MAX * 4 = %zu (sessizce sarildi; buffer cok kucuk!)\n",
           toplam);

    return 0;
}
