/* ct_util.c — M16.5 Bolum 6 Sv4: yeniden-kullanilabilir sabit-zamanli primitif kutuphanesi.
 *
 * ETIK CERCEVE (Bolum 12): savunma amacli; kripto-cevresi kod icin dalsiz yapi taslari.
 *
 * Bu, mini-projenin (ct_auth.c) uygulama tarafinin altindaki KUTUPHANE katmanidir:
 * gizli-veriye bagli dal/erisim icermeyen, her optimizasyon seviyesinde dalsiz kalan
 * primitifler. Hepsi maske-aritmetigi ile yazilmistir (compiler_breaks_ct.c dersi:
 * `if` yerine maske -> garanti kaynakta). Kendi self-test'i ile dogrulanir.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            ct_util.c -o ct_util
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

/* 0 == esit, 1 == farkli. Erken cikis YOK; sure yalnizca n'e bagli.
 * Sonucu 0/1'e dalsiz indirgeriz: (x | -x) >> (bit-1) sifir-disi icin 1 verir. */
int ct_diff(const unsigned char *a, const unsigned char *b, size_t n) {
    volatile unsigned char acc = 0;
    for (size_t i = 0; i < n; i++) acc = (unsigned char)(acc | (unsigned char)(a[i] ^ b[i]));
    unsigned x = acc;
    return (int)((x | (0u - x)) >> 31);   /* x!=0 -> 1, x==0 -> 0, dalsiz */
}

/* cond ? a : b, dalsiz (32-bit). cond in {0,1}. */
uint32_t ct_select(uint32_t cond, uint32_t a, uint32_t b) {
    uint32_t mask = (uint32_t)0 - cond;
    return (a & mask) | (b & ~mask);
}

/* n byte bulunmaz -> 1, herhangi biri sifir-disi -> 0. Dalsiz "all zero" testi. */
int ct_is_zero(const unsigned char *p, size_t n) {
    volatile unsigned char acc = 0;
    for (size_t i = 0; i < n; i++) acc = (unsigned char)(acc | p[i]);
    unsigned x = acc;
    return (int)(1u - ((x | (0u - x)) >> 31));   /* x==0 -> 1 */
}

/* a < b (unsigned 32-bit) -> 1, degilse 0; dalsiz. Kripto kosullu-secimlerde. */
uint32_t ct_lt(uint32_t a, uint32_t b) {
    /* (a - b) 64-bit'te tasarsa borrow biti set olur; onu ayikla. */
    uint64_t d = (uint64_t)a - (uint64_t)b;
    return (uint32_t)(d >> 63);
}

int main(void) {
    unsigned char x[4] = {1,2,3,4};
    unsigned char y[4] = {1,2,3,4};
    unsigned char z[4] = {1,2,9,4};
    unsigned char zero[4] = {0,0,0,0};

    int fails = 0;
    if (ct_diff(x, y, 4) != 0) { printf("FAIL ct_diff equal\n"); fails++; }
    if (ct_diff(x, z, 4) != 1) { printf("FAIL ct_diff differ\n"); fails++; }
    if (ct_select(1, 0xAA, 0xBB) != 0xAA) { printf("FAIL ct_select 1\n"); fails++; }
    if (ct_select(0, 0xAA, 0xBB) != 0xBB) { printf("FAIL ct_select 0\n"); fails++; }
    if (ct_is_zero(zero, 4) != 1) { printf("FAIL ct_is_zero true\n"); fails++; }
    if (ct_is_zero(x, 4) != 0) { printf("FAIL ct_is_zero false\n"); fails++; }
    if (ct_lt(3, 7) != 1) { printf("FAIL ct_lt <\n"); fails++; }
    if (ct_lt(7, 3) != 0) { printf("FAIL ct_lt >\n"); fails++; }
    if (ct_lt(5, 5) != 0) { printf("FAIL ct_lt ==\n"); fails++; }

    printf("ct_util self-test: %s (%d fail)\n", fails == 0 ? "PASS" : "FAIL", fails);
    return fails == 0 ? 0 : 1;
}
