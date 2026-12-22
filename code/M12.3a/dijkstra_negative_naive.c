/* dijkstra_negative_naive.c — NAIF / ZITLIK: NEGATIF bir kenari olan bir graph'ta
 * 'settled' (yerlesmis) kumeli Dijkstra. Bir dugum pop edilince sonsuza kadar
 * dondurulur; negatif bir kenar uzerinden sonradan kesfedilen daha ucuz bir yol
 * o zaman yok sayilir, boylece sonuc SESSIZCE YANLIStir. Dijkstra'nin greedy-choice
 * ispati negatif-olmayan agirlik GEREKTIRIR (M12.2 Bolum 4.3, greedy bozukluk ile
 * ayni hata modu). Negatif kenarlar icin Bellman-Ford kullan (bellman_ford.c). */
#include "wgraph.h"
#include "pqheap.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF LONG_MAX

static void dijkstra_naive(const struct wgraph *g, int src, long *dist) {
    bool *settled = calloc((size_t)g->V, sizeof *settled);
    if (!settled) return;
    for (int i = 0; i < g->V; i++) dist[i] = INF;
    dist[src] = 0;

    struct pqheap pq;
    pqheap_init(&pq);
    pqheap_push(&pq, 0, src);

    struct pqitem it;
    while (pqheap_pop_min(&pq, &it)) {
        int u = it.vertex;
        if (settled[u]) continue;
        settled[u] = true;                       /* sonsuza kadar donduruldu - bug */
        for (struct wedge *e = g->adj[u]; e; e = e->next)
            if (!settled[e->to] && dist[u] + e->weight < dist[e->to]) {
                dist[e->to] = dist[u] + e->weight;
                pqheap_push(&pq, dist[e->to], e->to);
            }
    }
    pqheap_free(&pq);
    free(settled);
}

int main(void) {
    /* 0->2 dogrudan 1'e mal olur, ama 0->1->2 = 2 + (-2) = 0, ki daha ucuz.
     * Negatif kenar 1->2 gevsetilmeden once dugum 2, 1'de yerlesir (settled). */
    struct wgraph *g = wgraph_create(3);
    if (!g) return 1;
    wgraph_add_edge(g, 0, 1, 2);
    wgraph_add_edge(g, 0, 2, 1);
    wgraph_add_edge(g, 1, 2, -2);

    long dist[3];
    dijkstra_naive(g, 0, dist);
    printf("Dijkstra (naive settled-set) with a negative edge:\n");
    for (int i = 0; i < 3; i++) printf("  dist[0->%d] = %ld\n", i, dist[i]);
    printf("  -> dist[0->2] should be 0 (via 0->1->2), got %ld -- SILENTLY WRONG.\n",
           dist[2]);

    wgraph_free(g);
    return 0;
}
