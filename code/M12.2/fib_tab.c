/* fib_tab.c — ASAGIDAN-YUKARI (bottom-up) dinamik programlama (tabulation).
 * Alt-problemleri taban durumlarindan yukariya dogru sirayla coz. Ozyineleme yok
 * (yani cagri-yigini derinlik riski yok, CWE-674) ve DONEN iki-degiskenli bir
 * pencereyle yalnizca O(1) bellek gerekir - tum tabloyu asla olusturmayiz. Urune
 * gonderdigin bicim budur: iteratif, O(n) zaman, O(1) bellek. fib_memo.c ile ayni
 * cevaplar. */
#include <stdio.h>

unsigned long fib(unsigned n) {
    if (n < 2) return n;
    unsigned long a = 0, b = 1;            /* fib(0), fib(1) */
    for (unsigned i = 2; i <= n; i++) {
        unsigned long c = a + b;           /* fib(i) */
        a = b;
        b = c;
    }
    return b;
}

int main(void) {
    unsigned ns[] = {15, 25, 35, 90};
    for (size_t i = 0; i < sizeof ns / sizeof ns[0]; i++)
        printf("fib(%2u) = %lu\n", ns[i], fib(ns[i]));
    return 0;
}
