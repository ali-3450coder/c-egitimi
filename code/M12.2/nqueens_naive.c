/* nqueens_naive.c — NAIF / GUVENLIK: budamasiz N-Queens.
 * Her satirin HER sutununa bir vezir koyar ve gecerliligi yalnizca TAM bir
 * tahtada kontrol eder. Bu, N^N yaprak yerlesimini kesfeder - ustel - budamali
 * aramaya (nqueens.c) karsi, ki o mahkum dallari erken terk eder. Dugumleri
 * saymak, budamanin ustel bir aramayi cozulebilir bir aramaya cevirdigini
 * gosterir. Bu, memoize-edilmemis ozyineleme (fib_naive.c) ile tam ayni hata
 * modu ve felaket regex geri-izlemesinin / ReDoS'un (Bolum 8) arkasindaki
 * motordur. */
#include <stdio.h>

static int           N;
static int           col[16];
static unsigned long solutions, nodes;

static int valid_full(void) {
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++) {
            if (col[i] == col[j]) return 0;
            if (col[i] - i == col[j] - j) return 0;
            if (col[i] + i == col[j] + j) return 0;
        }
    return 1;
}

static void solve(int r) {
    nodes++;
    if (r == N) { if (valid_full()) solutions++; return; }
    for (int c = 0; c < N; c++) {            /* budama YOK: her sutunu dene */
        col[r] = c;
        solve(r + 1);
    }
}

int main(void) {
    N = 8;
    solve(0);
    printf("N=%d (NO pruning): solutions=%lu  nodes explored=%lu  (= sum of N^r)\n",
           N, solutions, nodes);
    return 0;
}
