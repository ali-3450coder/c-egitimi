/* sign_compare_naive.c - NAIF. Ortuk (implicit) signed/unsigned
 * karsilastirmasina dayanir. Gercek -Wsign-compare uyarisini yakalamak
 * icin -Werror OLMADAN (yalnizca -Wall -Wextra) derlenir. Ortuk hali
 * asla urune sokma; donusumu acik yap (bkz. integer_promotion.c).
 * M02 Bolum 5/Bolum 7. */
#include <stdio.h>

int main(void)
{
    int s = -1;
    unsigned u = 1u;

    if (s < u) {                /* [uyari] -Wsign-compare: s unsigned'a cevrildi */
        puts("s < u   (what signed intuition expects)");
    } else {
        puts("s >= u  <-- surprise: -1 was converted to UINT_MAX");
    }
    return 0;
}
