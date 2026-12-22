/* asan_demo.c - AddressSanitizer'in yakaladigi heap-buffer-overflow.
 *
 * Ciplak bir SIGSEGV (ya da daha kotusu, sessiz bozulma) net bir rapora donusur:
 * ASan hatali erisimi (N boyutlu WRITE), tasan nesneyi VE tahsis stack'ini
 * (cok kucuk buffer'in nerede malloc edildigini) yazdirir.
 *
 * Build: gcc -g -O1 -fsanitize=address asan_demo.c -o asan_demo
 * NAIF: 8 baytlik bir heap buffer'a 10 bayt ("overflow!\0") yazar. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char *buf = malloc(8);            /* 8 bayt icin yer */
    if (!buf)
        return 1;
    strcpy(buf, "overflow!");         /* 9 karakter + NUL = 10 -> sonun 2 otesi */
    printf("%s\n", buf);
    free(buf);
    return 0;
}
