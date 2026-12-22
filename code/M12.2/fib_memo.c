/* fib_memo.c — YUKARIDAN-ASAGI (top-down) dinamik programlama (memoization).
 * fib_naive.c ile ayni yineleme, ama her fib(k) BIR KEZ hesaplanir ve onbelleklenir;
 * sonraki istekler onbellege vurur. Bu, ustel cagri agacini O(n)'e cokertir: n
 * ayri alt-problem, her biri tek sefer cozulur. Bedeli onbellek icin O(n) bellek.
 * Cokusu gostermek icin cagrilari sayariz. */
#include <stdio.h>
#include <string.h>

#define MAXN 91                  /* fib(90), unsigned long'a sigan en buyugudur */
static unsigned long memo[MAXN];
static int          have[MAXN];
static unsigned long g_calls;

static unsigned long fib(unsigned n) {
    g_calls++;
    if (n < 2) return n;
    if (have[n]) return memo[n];           /* onbellek isabeti: yeniden hesaplama yok */
    memo[n] = fib(n - 1) + fib(n - 2);
    have[n] = 1;
    return memo[n];
}

int main(void) {
    unsigned ns[] = {15, 25, 35};
    for (size_t i = 0; i < sizeof ns / sizeof ns[0]; i++) {
        memset(memo, 0, sizeof memo);
        memset(have, 0, sizeof have);
        g_calls = 0;
        unsigned long f = fib(ns[i]);
        printf("fib(%2u) = %-10lu calls = %lu\n", ns[i], f, g_calls);
    }
    /* memoization olceklenir: naif hicbir zaman bitmezken fib(90) aniliktir. */
    memset(memo, 0, sizeof memo);
    memset(have, 0, sizeof have);
    g_calls = 0;
    unsigned long f90 = fib(90);
    printf("fib(90) = %-20lu calls = %lu\n", f90, g_calls);
    return 0;
}
