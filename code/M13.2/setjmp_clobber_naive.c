/* setjmp_clobber_naive.c - NAIF / UB: non-volatile olan, setjmp() ile longjmp()
 * arasinda degistirilen bir yerel degiskenin, longjmp dondukten sonra
 * BELIRSIZ bir degeri vardir (ISO C 7.13.2.1p3). Derleyici onu bir register'da
 * tutabilir ve longjmp onu setjmp-oncesi degere geri yukler. 'volatile' onu bellege
 * zorlar ve guvenilir yapar. Not: -Wextra'nin -Wclobbered'i tam da bunu isaretler -
 * derleyici seni uyarir. Clobber'i gozlemlenebilir yapmak icin -O2 ile derliyoruz. M13.2. */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf env;

int main(void) {
    int          plain = 1;     /* non-volatile: longjmp sonrasi deger UB'dir */
    volatile int safe  = 1;     /* volatile: guvenilir sekilde korunur */

    if (setjmp(env) == 0) {
        plain = 99;             /* setjmp sonrasi, longjmp oncesi degistirildi */
        safe  = 99;
        longjmp(env, 1);
    }
    /* longjmp sonrasi: 'plain' 1 YA DA 99 olabilir (belirsiz); 'safe' 99'dur. */
    printf("after longjmp: plain=%d (UB; may not be 99), safe=%d\n", plain, safe);
    return 0;
}
