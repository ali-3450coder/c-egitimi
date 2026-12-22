/* safeint_demo.c - safeint'i normal ve tasma sinirlarinda calistirir.
 * Derleme: gcc ... safeint_demo.c safeint.c -o demo. M02 Bolum 11. */
#include <stdio.h>
#include <stdint.h>
#include "safeint.h"

int main(void)
{
    size_t r = 0;
    bool ok;

    /* Once cagir, sonra yazdir: arguman degerlendirme sirasi belirsizdir
     * (unspecified), bu yuzden 'r'yi cagriyla ayni printf icinde okumak
     * guvenilmezdir (M03/M04 sequence point'ler). */
    ok = safe_add_size(10, 20, &r);
    printf("add 10 + 20            : %s (%zu)\n", ok ? "ok" : "overflow", r);
    ok = safe_add_size(SIZE_MAX, 1, &r);
    printf("add SIZE_MAX + 1       : %s\n", ok ? "ok" : "overflow");

    ok = safe_mul_size(12, 10, &r);
    printf("mul 12 * 10            : %s (%zu)\n", ok ? "ok" : "overflow", r);
    ok = safe_mul_size(SIZE_MAX, 2, &r);
    printf("mul SIZE_MAX * 2       : %s\n", ok ? "ok" : "overflow");

    ok = to_size_checked(100, &r);
    printf("to_size_checked(100)   : %s (%zu)\n", ok ? "ok" : "reject", r);
    ok = to_size_checked(-1, &r);
    printf("to_size_checked(-1)    : %s\n", ok ? "ok" : "reject");
    return 0;
}
