/* graph_revisit_naive.c — NAIF. 'visited' kumesi OLMADAN DFS/gezinme. Bir
 * dugumun cok sayida yoldan erisilebildigi bir graph'ta, korumasiz bir
 * ozyineleme ayni dugumleri tekrar tekrar kesfeder. Burada bir "elmas merdiven"
 * (her katman ayrilir ve yeniden birlesir) dibe 2^K farkli yol verir; boylece
 * naif sayim USTELdir, dogru (visited-korumali) sayim ise yalnizca V dugumdur.
 * DONGUSU olan bir graph'ta ayni bug SONSUZ ozyineleme -> stack overflow'dur
 * (CWE-674, Bolum 8). Demonun sonlu kalmasi icin cevrimsiz (acyclic) bir
 * merdiven kullaniriz. M11.4b Bolum 7/Bolum 8. */
#include <stdio.h>
#include <stdbool.h>

enum { K = 12, N = 3 * K + 1 };        /* dugumler 0..3K */

static int  out[N][2];                 /* dugum basi en fazla 2 cikan-kenar */
static int  outn[N];

/* visited kumesi OLMADAN dugum ziyaretlerini say -> yeniden-ziyaretler patlar */
static long count_novisit(int u)
{
    long c = 1;
    for (int i = 0; i < outn[u]; i++) {
        c += count_novisit(out[u][i]);
    }
    return c;
}

/* visited kumesiyle say -> her dugum bir kez */
static long count_visited(int u, bool *seen)
{
    if (seen[u]) {
        return 0;
    }
    seen[u] = true;
    long c = 1;
    for (int i = 0; i < outn[u]; i++) {
        c += count_visited(out[u][i], seen);
    }
    return c;
}

int main(void)
{
    /* elmas merdiven: a_i -> b_i, c_i ; b_i,c_i -> a_{i+1} */
    for (int i = 0; i < K; i++) {
        int a = 3 * i;
        int b = 3 * i + 1;
        int c = 3 * i + 2;
        int next = 3 * i + 3;
        out[a][0] = b;  out[a][1] = c;  outn[a] = 2;
        out[b][0] = next;               outn[b] = 1;
        out[c][0] = next;               outn[c] = 1;
    }

    bool seen[N] = { false };
    long naive = count_novisit(0);
    long correct = count_visited(0, seen);

    printf("diamond ladder, K=%d, %d nodes:\n", K, N);
    printf("  NAIVE (no visited): %ld node visits  (exponential ~2^K)\n", naive);
    printf("  CORRECT (visited) : %ld node visits  (O(V) = %d)\n", correct, N);
    return 0;
}
