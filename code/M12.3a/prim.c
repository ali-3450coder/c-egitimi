/* prim.c — Prim ile MINIMUM SPANNING TREE (GREEDY + min-heap).
 * Agaci tek bir dugumden buyut, her zaman mevcut agaci terk eden en ucuz kenari
 * cekerek (aday kenarlarin min-heap'i, M11.1). Kruskal'dan (kruskal.c) farkli
 * strateji ama AYNI optimum toplam agirlik - iki greedy ispat, tek MST (cut
 * property). O((V+E) log V). kruskal.c ile ayni yonsuz graph. */
#include "wgraph.h"
#include "pqheap.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int V = 6;
    struct wgraph *g = wgraph_create(V);
    if (!g) return 1;
    wgraph_add_undirected(g, 0, 1, 4); wgraph_add_undirected(g, 0, 2, 4);
    wgraph_add_undirected(g, 1, 2, 2); wgraph_add_undirected(g, 2, 3, 3);
    wgraph_add_undirected(g, 2, 4, 2); wgraph_add_undirected(g, 3, 4, 3);
    wgraph_add_undirected(g, 3, 5, 2); wgraph_add_undirected(g, 4, 5, 3);

    bool *intree = calloc((size_t)V, sizeof *intree);
    if (!intree) { wgraph_free(g); return 1; }

    struct pqheap pq;
    pqheap_init(&pq);
    pqheap_push(&pq, 0, 0);                    /* dugum 0'da basla, giris maliyeti 0 */

    long total = 0;
    int count = 0;
    struct pqitem it;
    while (pqheap_pop_min(&pq, &it)) {
        int u = it.vertex;
        if (intree[u]) continue;              /* tembel silme */
        intree[u] = true;
        total += it.key;                      /* u'yu iceri ceken kenarin maliyeti */
        count++;
        for (struct wedge *e = g->adj[u]; e; e = e->next)
            if (!intree[e->to]) pqheap_push(&pq, e->weight, e->to);
    }
    printf("MST (Prim): total weight = %ld, vertices = %d\n", total, count);

    wgraph_free(g);
    pqheap_free(&pq);
    free(intree);
    return 0;
}
