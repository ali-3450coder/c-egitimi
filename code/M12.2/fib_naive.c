/* fib_naive.c — NAIF: ustel ozyineleme, YALNIZCA OGRETIM/ZITLIK.
 * fib(n) = fib(n-1) + fib(n-2), bellek olmadan AYNI alt-problemleri tekrar tekrar
 * hesaplar: cagri sayisinin kendisi phi^n (~1.618^n) gibi buyur. Patlamayi
 * somutlastirmak icin cagrilari sayariz, sonra memoization (fib_memo.c) ve
 * tabulation (fib_tab.c) ile duzeltiriz. Buyuk n icin bunu KULLANMA. */
#include <stdio.h>

static unsigned long g_calls;

static unsigned long fib(unsigned n) {
    g_calls++;
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);   /* iki ozyinelemeli cagri => ustel agac */
}

int main(void) {
    unsigned ns[] = {15, 25, 35};
    for (size_t i = 0; i < sizeof ns / sizeof ns[0]; i++) {
        g_calls = 0;
        unsigned long f = fib(ns[i]);
        printf("fib(%2u) = %-10lu calls = %lu\n", ns[i], f, g_calls);
    }
    return 0;
}
