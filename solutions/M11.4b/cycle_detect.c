/* cycle_detect.c — M11.4b Bolum 6 Sv4: 3-RENKLI DFS ile YONLU bir graph'ta dongu
 * tespiti. WHITE = ziyaret edilmemis, GRAY = su anki ozyineleme yiginlarinda,
 * BLACK = tamamen kesfedilmis. GRAY bir duguma giden kenar bir GERI KENAR (back
 * edge) -> bir dongu. (BLACK'e giden geri kenar sorun degil; o dugum zaten
 * bitmis.) Bu, tam olarak topolojik siralamanin cevrimsel bagimliliklari
 * reddetmek icin kullandigi kontroldur (M12). graph.c'ye baglanir. M11.4b Bolum 6. */
#include <stdio.h>
#include <stdlib.h>
#include "../../code/M11.4b/graph.h"

enum { WHITE, GRAY, BLACK };

static bool dfs_cycle(const struct graph *g, int u, int *color)
{
    color[u] = GRAY;                                /* ozyineleme yiginlarinda */
    for (const struct edge *e = g->adj[u]; e != NULL; e = e->next) {
        if (color[e->to] == GRAY) {
            return true;                            /* geri kenar -> dongu */
        }
        if (color[e->to] == WHITE && dfs_cycle(g, e->to, color)) {
            return true;
        }
    }
    color[u] = BLACK;                               /* tamamen kesfedildi */
    return false;
}

static bool has_cycle(const struct graph *g)
{
    int *color = calloc((size_t)g->n, sizeof *color);   /* WHITE = 0 */
    if (color == NULL) {
        return false;
    }
    bool cyclic = false;
    for (int v = 0; v < g->n && !cyclic; v++) {
        if (color[v] == WHITE && dfs_cycle(g, v, color)) {
            cyclic = true;
        }
    }
    free(color);
    return cyclic;
}

int main(void)
{
    /* graph 1: 0 -> 1 -> 2 -> 0  (bir dongu) */
    struct graph *g1 = graph_new(3);
    if (g1 == NULL) {
        return 1;
    }
    graph_add_edge(g1, 0, 1);
    graph_add_edge(g1, 1, 2);
    graph_add_edge(g1, 2, 0);
    printf("graph1 (0->1->2->0) has cycle: %s\n", has_cycle(g1) ? "yes" : "no");
    graph_free(g1);

    /* graph 2: 0 -> 1 -> 2, 0 -> 2  (bir DAG) */
    struct graph *g2 = graph_new(3);
    if (g2 == NULL) {
        return 1;
    }
    graph_add_edge(g2, 0, 1);
    graph_add_edge(g2, 1, 2);
    graph_add_edge(g2, 0, 2);
    printf("graph2 (0->1->2, 0->2) has cycle: %s\n", has_cycle(g2) ? "yes" : "no");
    graph_free(g2);

    return 0;
}
