/* ubsan_demo.c - UndefinedBehaviorSanitizer'in yakaladigi signed integer overflow
 * (M02 koprusu).
 *
 * Signed overflow UB'dir: derleyici asla olmadigini varsayip bu varsayima gore
 * optimize edebilir (M02 Bolum 7). UBSan aritmetigi enstrumante eder ve UB anindaki
 * tam ifadeyi + operand degerlerini runtime'da yazdirir.
 *
 * Build: gcc -g -O1 -fsanitize=undefined ubsan_demo.c -o ubsan_demo
 * NAIF: INT_MAX + 100 (argc bunu sabit-katlayicidan uzak tutar). */

#include <stdio.h>
#include <limits.h>

int main(int argc, char **argv)
{
    (void)argv;
    int x = INT_MAX - 1 + argc;       /* argc>=1 -> x runtime'da INT_MAX'e ulasir */
    int y = x + 100;                  /* signed overflow -> UBSan runtime hatasi */
    printf("y = %d\n", y);
    return 0;
}
