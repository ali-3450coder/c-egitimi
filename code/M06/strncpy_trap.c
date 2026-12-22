/* strncpy_trap.c - NAIF tuzak. strncpy en fazla n bayt kopyalar ve once
 * limite carparsa sona NUL EKLEMEZ. Hedef bu durumda gecerli bir C string'i
 * degildir; onu okumak [UB]'dir. Eksik sonlandiriciyi ortaya cikarmak icin
 * buffer'i zehirliyoruz, sonra elle duzeltmeyi gosteriyoruz. M06 Bolum 7. */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char dst[16];
    memset(dst, 'X', sizeof dst);     /* NUL olmayan dolgu bug'i aciga cikarir */

    /* n=3 < strlen("hello"): 'h','e','l' kopyalar ve durur - NUL YOK. */
    strncpy(dst, "hello", 3);
    /* dst artik "helXXXX..." - NUL ile sonlandirilmamis. Burada printf("%s", dst)
     * veriyi asarak okurdu [UB]. Duzeltme aciktir: */
    dst[3] = '\0';

    printf("strncpy(...,3) + manual NUL: dst='%s'  (must terminate yourself)\n",
           dst);
    return 0;
}
