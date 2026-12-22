/* ct_select.c — M16.5 Bolum 5: dalsiz (branchless) sabit-zamanli kosullu secim/takas.
 *
 * ETIK CERCEVE (Bolum 12): savunma amacli constant-time yapi taslari.
 *
 * PROBLEM: `if (secret_bit) x = a; else x = b;` gizli-veriye bagli DAL uretir. Dal
 * yon tahmini (branch prediction, M03/M12.1) ve komut-onbellegi gizli biti sizdirir.
 * COZUM: gizli biti once "tum-1 / tum-0" MASKE'ye cevir, sonra maske ile aritmetik yap.
 *
 *   mask = 0 - (word)cond   // cond in {0,1}  ->  mask in {0x000..0, 0xFFF..F}
 *   sonuc = (a & mask) | (b & ~mask)   // cond ? a : b   -- dal YOK
 *
 * Bu, kripto kutuphanelerinde (constant-time sabit tablo erisimi, RSA/ECC kosullu
 * takas) her yerde gorunur. M03 bit-hile bilgisinin guvenlik odulu.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            ct_select.c -o ct_select
 */
#include <stdio.h>
#include <stdint.h>

/* cond 0 veya 1 olmali. Donen: cond ? a : b, DALSIZ. */
static uint32_t ct_select_u32(uint32_t cond, uint32_t a, uint32_t b) {
    uint32_t mask = (uint32_t)0 - cond;      /* 1 -> 0xFFFFFFFF, 0 -> 0x00000000 */
    return (a & mask) | (b & ~mask);
}

/* cond ? (a,b takas) : (dokunma) — DALSIZ. Kripto'da gizli-bagli takasin temeli. */
static void ct_cswap_u32(uint32_t cond, uint32_t *a, uint32_t *b) {
    uint32_t mask = (uint32_t)0 - cond;
    uint32_t t = mask & (*a ^ *b);           /* cond=0 -> t=0 (etkisiz); cond=1 -> t=a^b */
    *a ^= t;
    *b ^= t;
}

int main(void) {
    printf("ct_select(1, 0xAAAA, 0xBBBB) = 0x%X\n", ct_select_u32(1, 0xAAAA, 0xBBBB));
    printf("ct_select(0, 0xAAAA, 0xBBBB) = 0x%X\n", ct_select_u32(0, 0xAAAA, 0xBBBB));

    uint32_t x = 0x1111, y = 0x2222;
    ct_cswap_u32(1, &x, &y);
    printf("cswap(1): x=0x%X y=0x%X (takas oldu)\n", x, y);
    ct_cswap_u32(0, &x, &y);
    printf("cswap(0): x=0x%X y=0x%X (dokunulmadi)\n", x, y);
    printf("GARANTI: hicbir yolda gizli-veriye bagli DAL yok; sure sabit.\n");
    return 0;
}
