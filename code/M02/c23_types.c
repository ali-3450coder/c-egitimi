/* c23_types.c - bu toolchain'de derlenen modern C23 tip/anahtar-kelime
 * ozellikleri. Kurulum: gcc -std=c2x  (gcc 13 C23'u 'c2x' olarak yazar);
 * clang 18 -std=c23 kabul eder. M02 Bolum 4 [C23].
 *
 * Burada DERLENMEZ (gcc 14+/clang gerekir): _BitInt(N) ve <stdckdint.h>
 * (ckd_add/ckd_mul). Bunlar modulde kavramsal olarak islenir ve buna gore
 * etiketlenir - yanlis "dogrulandi" iddiasi yapilmaz. */
#include <stdio.h>

/* static_assert C23'te bir anahtar kelimedir (onceden _Static_assert idi /
 * <assert.h> gerektiriyordu). Derleme-zamani kontrolu, sifir calisma-zamani
 * maliyeti. */
static_assert(sizeof(int) >= 4, "this curriculum assumes >=32-bit int");

int main(void)
{
    bool ready = true;            /* bool/true/false anahtar kelime [C23] */
    int *p     = nullptr;         /* nullptr: tipli null pointer    [C23] */
    constexpr int N = 8;          /* constexpr nesne                [C23] */
    int flags  = 0b1010'1100;     /* ikili literal + basamak ayraci [C23] = 172 */
    typeof(flags) copy = flags;   /* typeof                          [C23] */

    printf("ready=%d  p=%p  N=%d  flags=%d  copy=%d\n",
           ready, (void *)p, N, flags, copy);
    return 0;
}
