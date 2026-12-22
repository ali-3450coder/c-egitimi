/* safe_mul.c - Sv3 cozumu: tasmaya karsi guvenli size_t carpma.
 * malloc(n * size) ardindaki dogru savunma. M02 Bolum 6/Bolum 8. */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* a*b SIZE_MAX'i tasiracaksa false doner (*out'a yazmadan). */
bool safe_mul_size(size_t a, size_t b, size_t *out)
{
    if (a != 0 && b > SIZE_MAX / a) {   /* bolme tasamaz */
        return false;
    }
    *out = a * b;
    return true;
}

int main(void)
{
    size_t r = 0;
    bool ok;

    /* Once cagir, SONRA yazdir. Cagriyi ve 'r' okumasini tek printf'te
     * birlestirmek guvensizdir: arguman degerlendirme sirasi belirsizdir
     * (unspecified), yani 'r' cagri onu yazmadan once okunabilir
     * (M03/M04 sequence point'ler). */
    ok = safe_mul_size(12, 10, &r);
    printf("12 * 10        = %s (%zu)\n", ok ? "ok" : "overflow", r);

    ok = safe_mul_size(SIZE_MAX, 2, &r);
    printf("SIZE_MAX * 2   = %s\n", ok ? "ok" : "overflow");

    ok = safe_mul_size(SIZE_MAX / 2, 2, &r);
    printf("(SIZE_MAX/2)*2 = %s (%zu)\n", ok ? "ok" : "overflow", r);
    return 0;
}
