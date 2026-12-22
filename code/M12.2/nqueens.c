/* nqueens.c — GERI-IZLEME (backtracking): NxN tahtaya N vezir yerlestir, hicbiri
 * digerine saldirmasin. Satir basina bir vezir koy; her aday sutun icin, o ana
 * kadar yerlestirilen tum vezirlere karsi GUVENLIYSE koy ve ozyinele; degilse
 * BUDA (prune) - o olu dali asla kesfetme. Backtracking = kismi cozumler
 * uzerinde uygunluk-budamali DFS. Budamasiz kaba kuvvetle (nqueens_naive.c,
 * Bolum 8) karsilastirmak icin cozumleri ve kesfedilen DUGUMLERI sayariz. */
#include <stdio.h>

static int           N;
static int           col[32];           /* col[r] = r satirindaki vezirin sutunu */
static unsigned long solutions, nodes;

static int safe(int r, int c) {
    for (int i = 0; i < r; i++) {
        if (col[i] == c) return 0;               /* ayni sutun */
        if (col[i] - i == c - r) return 0;       /* ayni '\' capraz */
        if (col[i] + i == c + r) return 0;       /* ayni '/' capraz */
    }
    return 1;
}

static void solve(int r) {
    nodes++;
    if (r == N) { solutions++; return; }
    for (int c = 0; c < N; c++)
        if (safe(r, c)) {                        /* BUDA: yalnizca guvenliyse ozyinele */
            col[r] = c;
            solve(r + 1);
        }
}

int main(void) {
    N = 8;
    solve(0);
    printf("N=%d (with pruning): solutions=%lu  nodes explored=%lu\n",
           N, solutions, nodes);
    return 0;
}
