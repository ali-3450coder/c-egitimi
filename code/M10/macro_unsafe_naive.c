/* macro_unsafe_naive.c - NAIF. Iki klasik fonksiyon-benzeri makro hatasi, ikisi
 * de derleyiciye gorunmez (o calistiginda makro metni coktan gitmistir).
 * (1) PARANTEZ YOK: SQUARE(1+1), 4 degil 1+1*1+1 = 3'e genisler - preprocessor
 *     KOR metin ikamesidir ve operator precedence'i hakkinda hicbir sey bilmez.
 * (2) COKLU DEGERLENDIRME: SQUARE(next_val()), next_val()*next_val()'e genisler
 *     -> argumanin yan etkisi IKI KEZ olusur.
 * ASLA makrolari boyle yazma (bkz. macro_safe.c). M10 Bolum 7. */
#include <stdio.h>

#define SQUARE(x) x * x          /* BUG: eksik parantezler */

static int calls = 0;
static int next_val(void)
{
    calls++;
    return 5;
}

int main(void)
{
    printf("SQUARE(1+1) = %d  (expected 4; macro is 1+1*1+1)\n", SQUARE(1 + 1));

    int r = SQUARE(next_val());  /* next_val() * next_val() -> iki kez cagrilir */
    printf("SQUARE(next_val()) = %d, but next_val() ran %d times (expected 1)\n",
           r, calls);
    return 0;
}
