/* overflow_ub.c - tasmanin iki yuzu:
 *   unsigned  -> TANIMLI modulo sarma (standart garanti eder)
 *   signed    -> TANIMSIZ davranis [UB] (UBSan calisma-zamaninda yakalar)
 * Bu ayrim koca bir zafiyet sinifinin kaynagidir (M16).
 * M02 Bolum 5/Bolum 7. */
#include <stdio.h>
#include <limits.h>

int main(void)
{
    /* TANIMLI: unsigned aritmetik modulo 2^N'dir. Buna guvenebilirsin. */
    unsigned umax = UINT_MAX;
    printf("UINT_MAX + 1 = %u   (DEFINED: wraps to 0)\n", umax + 1u);

    /* [UB]: signed tasma. Sanitizer olmadan derleyici sarilmis bir deger
     * basabilir, kontrolu optimize edip silebilir ya da baska her seyi
     * yapabilir - standart hicbir soz vermez. -fsanitize=undefined ile
     * burada yakalanir (trap). */
    int imax = INT_MAX;
    printf("INT_MAX  + 1 = %d   (UNDEFINED: do not trust)\n", imax + 1);
    return 0;
}
