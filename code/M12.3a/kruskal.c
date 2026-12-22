/* kruskal.c — Kruskal ile MINIMUM SPANNING TREE (GREEDY + union-find).
 * Tum kenarlari agirliga gore artan sirala (M12.1), sonra onlari gezerek uc
 * noktalari henuz bagli olmayan her kenari ekle (union-find, uf.c) - dongulerden
 * kacinmak icin gerisini atla. Greedy, CUT PROPERTY ile kanitli sekilde
 * optimaldir: herhangi bir cut'i gecen en hafif kenar bir MST'ye aittir. Sonucun
 * V-1 kenari vardir. O(E log E), siralamanin hakim oldugu. */
#include "uf.h"
#include <stdio.h>
#include <stdlib.h>

struct edge { int u, v, w; };

static int cmp_w(const void *a, const void *b) {
    const struct edge *x = a, *y = b;
    return (x->w > y->w) - (x->w < y->w);     /* tasma-guvenli (M12.1 Bolum 4.4) */
}

int main(void) {
    struct edge edges[] = {
        {0, 1, 4}, {0, 2, 4}, {1, 2, 2}, {2, 3, 3},
        {2, 4, 2}, {3, 4, 3}, {3, 5, 2}, {4, 5, 3},
    };
    size_t m = sizeof edges / sizeof edges[0];
    int V = 6;

    qsort(edges, m, sizeof edges[0], cmp_w);

    struct uf u;
    if (!uf_init(&u, V)) return 1;
    long total = 0;
    int picked = 0;
    printf("MST edges (Kruskal):\n");
    for (size_t i = 0; i < m && picked < V - 1; i++)
        if (uf_union(&u, edges[i].u, edges[i].v)) {     /* henuz bagli degil */
            printf("  %d-%d (w=%d)\n", edges[i].u, edges[i].v, edges[i].w);
            total += edges[i].w;
            picked++;
        }
    printf("total weight = %ld, edges = %d (V-1 = %d)\n", total, picked, V - 1);

    uf_free(&u);
    return 0;
}
