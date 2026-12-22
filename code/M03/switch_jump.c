/* switch_jump.c - switch fallthrough (kasitli, etiketli) ve yogun jump
 * table'lar. Yogun durumlarda derleyici hesaplanmis bir jump uretir (O(1));
 * seyrek durumlarda bir karsilastirma zinciri. square_select()'in
 * assembly'sine bkz. M03 Bolum 5. M03 Bolum 3. */
#include <stdio.h>

const char *classify(int c)
{
    switch (c) {
    case 0:
        return "zero";
    case 1:   /* alt satira gec (fall through) */
    case 2:   /* alt satira gec (fall through) */
    case 3:
        return "small (1-3)";
    default:
        return "other";
    }
}

/* Yogun 0..4 -> derleyici bir jump table kurar (Bolum 5'te dogrulandi). */
int square_select(int n)
{
    switch (n) {
    case 0:  return 0;
    case 1:  return 1;
    case 2:  return 4;
    case 3:  return 9;
    case 4:  return 16;
    default: return -1;
    }
}

int main(void)
{
    for (int i = -1; i <= 4; i++) {
        printf("%2d -> %-12s sq=%d\n", i, classify(i), square_select(i));
    }
    return 0;
}
