/* wgraph.c — wgraph.h icin tanimlar. M12.3a. */
#include "wgraph.h"
#include <stdlib.h>

struct wgraph *wgraph_create(int V) {
    if (V <= 0) return NULL;
    struct wgraph *g = malloc(sizeof *g);
    if (!g) return NULL;
    g->V = V;
    g->adj = calloc((size_t)V, sizeof *g->adj);
    if (!g->adj) { free(g); return NULL; }
    return g;
}

bool wgraph_add_edge(struct wgraph *g, int from, int to, int weight) {
    if (from < 0 || from >= g->V || to < 0 || to >= g->V) return false;
    struct wedge *e = malloc(sizeof *e);
    if (!e) return false;
    e->to = to;
    e->weight = weight;
    e->next = g->adj[from];      /* basa ekle: O(1) ekleme */
    g->adj[from] = e;
    return true;
}

bool wgraph_add_undirected(struct wgraph *g, int a, int b, int weight) {
    /* Not: ikinci ekleme OOM'da basarisiz olursa yarim-kenar kalir; bu demolar
     * icin kabul edilebilir, production bir graph geri alirdi (rollback). */
    return wgraph_add_edge(g, a, b, weight) && wgraph_add_edge(g, b, a, weight);
}

void wgraph_free(struct wgraph *g) {
    if (!g) return;
    for (int i = 0; i < g->V; i++) {
        struct wedge *e = g->adj[i];
        while (e) {
            struct wedge *n = e->next;
            free(e);
            e = n;
        }
    }
    free(g->adj);
    free(g);
}
