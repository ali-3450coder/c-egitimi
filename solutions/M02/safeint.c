/* safeint.c - guvenli tamsayi arac setinin uygulamasi. M02 Bolum 11. */
#include "safeint.h"
#include <stdint.h>

bool safe_add_size(size_t a, size_t b, size_t *out)
{
    if (a > SIZE_MAX - b) {     /* a + b, SIZE_MAX'i asardi */
        return false;
    }
    *out = a + b;
    return true;
}

bool safe_mul_size(size_t a, size_t b, size_t *out)
{
    if (a != 0 && b > SIZE_MAX / a) {
        return false;
    }
    *out = a * b;
    return true;
}

bool to_size_checked(long v, size_t *out)
{
    /* Negatif degerler sessizce dev bir size_t'ye donusmemeli (M02 Bolum 8).
     * LP64'te negatif-olmayan bir long her zaman size_t'ye sigar; guvenlik
     * acisindan onemli koruma isaret (sign) kontroludur. */
    if (v < 0) {
        return false;
    }
    *out = (size_t)v;
    return true;
}
