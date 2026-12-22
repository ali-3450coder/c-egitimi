/* power.c — BOL & YONET (divide & conquer): hizli usalma (ikili usalma).
 * x^n = (x^(n/2))^2, n tekse bir fazladan x ile carpilir. Her adimda usu
 * yariya bolmek, naif O(n) yerine O(log n) carpma verir. Merge sort (M12.1
 * Bolum 5) ile ayni bol-ve-yonet bicimidir: problemi bol, bir alt-problem coz,
 * birlestir. Farki somutlastirmak icin carpmalari sayariz. */
#include <stdio.h>

/* ozyinelemeli D&C; carpmalari *muls ile sayar. */
static unsigned long fast_pow(unsigned long base, unsigned exp, unsigned long *muls) {
    if (exp == 0) return 1;
    unsigned long half = fast_pow(base, exp / 2, muls);
    (*muls)++;
    unsigned long sq = half * half;                 /* birlestir: yarinin karesi */
    if (exp & 1u) {                                 /* tek: bir fazladan carpan */
        (*muls)++;
        return sq * base;
    }
    return sq;
}

static unsigned long naive_pow(unsigned long base, unsigned exp, unsigned long *muls) {
    unsigned long r = 1;
    for (unsigned i = 0; i < exp; i++) {
        (*muls)++;
        r *= base;
    }
    return r;
}

int main(void) {
    unsigned long m_fast = 0, m_naive = 0;
    unsigned long fp = fast_pow(2, 20, &m_fast);
    unsigned long np = naive_pow(2, 20, &m_naive);
    printf("2^20: fast=%lu muls=%lu | naive=%lu muls=%lu\n", fp, m_fast, np, m_naive);

    m_fast = 0;
    unsigned long big = fast_pow(3, 40, &m_fast);   /* 3^40 mod 2^64 sarar: demo icin sorunsuz */
    printf("3^40 (mod 2^64) = %lu  fast muls=%lu (naive would be 40)\n", big, m_fast);
    return 0;
}
