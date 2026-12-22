/* conditional_bp.c - tam olarak tek bir dongu iterasyonunda ortaya cikan hata.
 *
 * i==5'teki bug'a ulasmak icin 0..4'u tek tek gecmek zaman kaybidir. KOSULLU
 * bir breakpoint yalnizca kosul saglandiginda durur:
 *   break conditional_bp.c:<divisor line> if i == 5
 *   run            -> i==5'te durur, divisor 0 olmak uzeredir
 *   print divisor  -> 0  (yaklasan SIGFPE'nin kok nedeni)
 *
 * Build: gcc -g -O0 conditional_bp.c -o conditional_bp
 * NAIF: i==5'te tamsayi sifira bolme (SIGFPE). */

#include <stdio.h>

int main(void)
{
    for (int i = 0; i < 10; i++) {
        int divisor = 5 - i;          /* i == 5'te 0 olur */
        int result = 100 / divisor;   /* i == 5'te SIGFPE (tamsayi sifira bolme) */
        printf("i=%d -> %d\n", i, result);
    }
    return 0;
}
