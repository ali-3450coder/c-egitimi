/* bellman_ford.c — negatif kenarlara IZIN VEREN ve negatif dongulari TESPIT EDEN
 * DINAMIK PROGRAMLAMA en-kisa yollar. Her kenari V-1 kez gevset: k turdan sonra
 * en fazla k kenar kullanan tum en-kisa yollar dogrudur, ve basit bir en-kisa yol
 * en fazla V-1 kenar kullanir. V. gevsetme gecisi hala bir seyi iyilestiriyorsa,
 * erisilebilir bir negatif dongu vardir (sonlu bir en-kisa yol yoktur). O(V*E) -
 * Dijkstra'dan yavas, ama greedy'nin cozemedigini cozer (M12.2 DP paradigmasi). */
#include "wgraph.h"
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define INF LONG_MAX

/* Erisilebilir negatif dongu YOKSA true doner; dist'i buna gore doldurur. */
static bool bellman_ford(const struct wgraph *g, int src, long *dist) {
    for (int i = 0; i < g->V; i++) dist[i] = INF;
    dist[src] = 0;

    for (int round = 0; round < g->V - 1; round++)
        for (int u = 0; u < g->V; u++) {
            if (dist[u] == INF) continue;
            for (struct wedge *e = g->adj[u]; e; e = e->next)
                if (dist[u] + e->weight < dist[e->to])
                    dist[e->to] = dist[u] + e->weight;
        }

    for (int u = 0; u < g->V; u++) {              /* bir fazladan gecis: hala gevsiyor mu? */
        if (dist[u] == INF) continue;
        for (struct wedge *e = g->adj[u]; e; e = e->next)
            if (dist[u] + e->weight < dist[e->to])
                return false;                     /* negatif dongu */
    }
    return true;
}

int main(void) {
    /* naif Dijkstra'yi bozan negatif-kenar graph'i - burada dogru */
    struct wgraph *g = wgraph_create(3);
    if (!g) return 1;
    wgraph_add_edge(g, 0, 1, 2);
    wgraph_add_edge(g, 0, 2, 1);
    wgraph_add_edge(g, 1, 2, -2);
    long dist[3];
    bool ok = bellman_ford(g, 0, dist);
    printf("Bellman-Ford (negative edge): cycle=%s\n", ok ? "none" : "NEGATIVE");
    for (int i = 0; i < 3; i++) printf("  dist[0->%d] = %ld\n", i, dist[i]);
    wgraph_free(g);

    /* gercek bir negatif dongu: 0->1(1), 1->2(-3), 2->0(1) toplami -1 */
    struct wgraph *gc = wgraph_create(3);
    if (!gc) return 1;
    wgraph_add_edge(gc, 0, 1, 1);
    wgraph_add_edge(gc, 1, 2, -3);
    wgraph_add_edge(gc, 2, 0, 1);
    long d2[3];
    printf("negative-cycle graph: %s\n",
           bellman_ford(gc, 0, d2) ? "none" : "NEGATIVE CYCLE detected");
    wgraph_free(gc);
    return 0;
}
