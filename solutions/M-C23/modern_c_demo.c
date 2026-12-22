/* modern_c_demo.c — Sv4 COZUM surucusu: modern_c.h shim'ini KANITLAR.
 *
 * KRITIK: bu dosya HEM -std=c17 HEM -std=c2x ile TEMIZ derlenir.
 *   gcc -std=c17  ... : shim geri-dusum yolu (stdbool, _Static_assert, __attribute__)
 *   gcc -std=c2x  ... : shim C23 yolu (bool keyword, static_assert, [[nodiscard]])
 * Ayni kaynak, ayni gorunum -> "kademeli benimseme" tezi calisir.
 */
#include <stdio.h>
#include "modern_c.h"

/* Header nullptr'i ya C23 keyword ya NULL yapti; MC_NODISCARD ise
 * ya [[nodiscard]] ya __attribute__((warn_unused_result)). */
MC_NODISCARD static int guvenli_bol(int a, int b, int *out) {
    if (out == nullptr || b == 0) return -1;   /* nullptr her iki dunyada calisir */
    *out = a / b;
    return 0;
}

int main(void) {
    /* MC_STATIC_ASSERT: C23 tek-arg veya C11 mesajli -> saydam. */
    MC_STATIC_ASSERT(sizeof(int) >= 2);

    MC_BOOL tamam = true;
    int q;
    if (guvenli_bol(84, 2, &q) == 0) {   /* nodiscard donusu tuketildi */
        printf("84 / 2 = %d\n", q);
    } else {
        tamam = false;
    }

    MC_MAYBE_UNUSED int hata_ayikla = 0;   /* bazi build'lerde kullanilmaz */

    if (guvenli_bol(1, 0, &q) != 0) {
        printf("sifira bolme reddedildi\n");
    }

    printf("tamam = %d\n", (int)tamam);
    printf("standart = %s\n",
#if MC_C23
           "C23 yolu (-std=c2x)");
#else
           "C17 geri-dusum yolu (-std=c17)");
#endif
    return 0;
}
