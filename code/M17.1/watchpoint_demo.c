/* watchpoint_demo.c - bir deger beklenmedik sekilde degisir; KIM ve NEREDE bul.
 *
 * g_limit 100 kalmali, ama buggy_reset() sonrasi 7 olur. Tahmin etmek yerine bir
 * gdb DONANIM watchpoint'i koy:
 *   watch g_limit
 *   run            -> g_limit yazildigi an durur
 *   bt             -> suclu frame olarak buggy_reset'i adlandirir
 * CPU'nun debug register'lari bunu neredeyse bedava yapar (single-step yok).
 *
 * Build: gcc -g -O0 watchpoint_demo.c -o watchpoint_demo
 * NAIF: basibos bir pointer yazimi bir invariant'i bozar (klasik "degiskenimi
 * kim bozdu?" bug'i). */

#include <stdio.h>

static int g_limit = 100;             /* invariant: her zaman 100 olmali */

static void show(void)
{
    printf("limit = %d\n", g_limit);
}

/* Sifirlanacak bir scratch buffer verilir - ama main ona invariant'in adresini verir. */
static void buggy_reset(int *scratch)
{
    scratch[0] = 7;                   /* scratch == &g_limit ise invariant olur */
}

int main(void)
{
    show();                           /* 100 */
    buggy_reset(&g_limit);            /* BUG: &g_limit'i "scratch" olarak gecirir */
    show();                           /* simdi 7 - watchpoint yazimi yakaladi */
    return 0;
}
