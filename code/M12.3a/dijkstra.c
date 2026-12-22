/* dijkstra.c — GREEDY tek-kaynakli en-kisa yollar (NEGATIF-OLMAYAN agirliklar).
 * Bir min-heap'ten en yakin yerlesmemis dugumu tekrar tekrar cikar ve kenarlarini
 * gevset (relax). Greedy burada DOGRUdur: negatif-olmayan agirliklarla, bir dugum
 * pop edildigi an uzakligi kesindir - sonraki hicbir yol onu alta kesemez
 * (greedy-choice ozelligi, M12.2 Bolum 4.3). Negatif agirliklar o ispati bozar
 * (dijkstra_negative_naive.c). Ikili heap ile O((V+E) log V) (M11.1). */
#include "wgraph.h"
#include "pqheap.h"
#include <stdio.h>
#include <limits.h>

#define INF LONG_MAX

/* dist[0..V)'yi doldurur; ulasilamayan INF kalir. parent[] (NULL degilse)
 * yeniden-kurma icin en-kisa-yol agacini alir. */
static bool dijkstra(const struct wgraph *g, int src, long *dist, int *parent) {
    for (int i = 0; i < g->V; i++) { dist[i] = INF; if (parent) parent[i] = -1; }
    dist[src] = 0;

    struct pqheap pq;
    pqheap_init(&pq);
    if (!pqheap_push(&pq, 0, src)) { pqheap_free(&pq); return false; }

    struct pqitem it;
    while (pqheap_pop_min(&pq, &it)) {
        int u = it.vertex;
        if (it.key > dist[u]) continue;                /* bayat girdi: atla */
        for (struct wedge *e = g->adj[u]; e; e = e->next) {
            long nd = dist[u] + e->weight;
            if (nd < dist[e->to]) {
                dist[e->to] = nd;
                if (parent) parent[e->to] = u;
                if (!pqheap_push(&pq, nd, e->to)) { pqheap_free(&pq); return false; }
            }
        }
    }
    pqheap_free(&pq);
    return true;
}

int main(void) {
    struct wgraph *g = wgraph_create(5);
    if (!g) return 1;
    wgraph_add_edge(g, 0, 1, 10); wgraph_add_edge(g, 0, 3, 5);
    wgraph_add_edge(g, 1, 2, 1);  wgraph_add_edge(g, 1, 3, 2);
    wgraph_add_edge(g, 3, 1, 3);  wgraph_add_edge(g, 3, 2, 9);
    wgraph_add_edge(g, 3, 4, 2);  wgraph_add_edge(g, 2, 4, 4);

    long dist[5];
    int  parent[5];
    dijkstra(g, 0, dist, parent);
    for (int i = 0; i < 5; i++)
        printf("dist[0->%d] = %ld\n", i, dist[i]);

    wgraph_free(g);
    return 0;
}
