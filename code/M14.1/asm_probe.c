/* asm_probe.c - M14.1 Bolum 5: data race'in MEKANIK koku.
 *
 * race_naive.c artislari "kaybeder" cunku `counter++` tek bir bolunmez islem
 * degildir. Bu dosya read-modify-write'i izole eder, boylece uretilen assembly
 * (gcc -O2 -S -masm=intel) ikinci bir thread'in araya girebilecegi uc ayri
 * adimi gosterir. Atomik alternatif (tek bir `lock` onekli komut) M14.2'nin
 * konusu - burada yalnizca problemi aciga cikariyoruz.
 *
 * Incele: gcc -O2 -S -masm=intel asm_probe.c -o asm_probe.s ; sonra inc_plain'i oku.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            asm_probe.c -o asm_probe
 */
#include <stdio.h>

long counter = 0;                         /* extern linkage: derleyici RMW'yi eleyemez */

/* Atomik degil: -O2'de bu load (mov) / increment (add) / store (mov) -
 * uc adim, her birinin arasinda baska bir thread icin bir pencere. */
void inc_plain(void) {
    counter++;
}

int main(void) {
    inc_plain();
    printf("counter = %ld  (see inc_plain in `gcc -O2 -S -masm=intel asm_probe.c`)\n",
           counter);
    return 0;
}
