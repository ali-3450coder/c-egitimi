/* toposort.c — Kahn algoritmasi ile TOPOLOJIK SIRALAMA (in-degree'ler uzerinde BFS).
 * in-degree'si 0 olan bir dugumu tekrar tekrar yay (emit) ve ardillarinin
 * in-degree'sini azalt. Tum V dugum yayilirsa, o sira her kenari u->v (u, v'den
 * once) saglar; daha az yayilirsa, kalan dugumler bir DONGU olusturur ve gecerli
 * bir sira yoktur. Standart build/bagimlilik-siralama algoritmasi (Bolum 10). O(V+E). */
#include "wgraph.h"
#include <stdio.h>
#include <stdlib.h>

/* Yayilan sayiyi doner; < V ise bir dongu vardir. order[]'i o on-ek ile doldurur. */
static int toposort(const struct wgraph *g, int *order) {
    int V = g->V;
    int *indeg = calloc((size_t)V, sizeof *indeg);
    int *queue = malloc((size_t)V * sizeof *queue);
    if (!indeg || !queue) { free(indeg); free(queue); return -1; }

    for (int u = 0; u < V; u++)
        for (struct wedge *e = g->adj[u]; e; e = e->next) indeg[e->to]++;

    int qh = 0, qt = 0;
    for (int i = 0; i < V; i++) if (indeg[i] == 0) queue[qt++] = i;

    int emitted = 0;
    while (qh < qt) {
        int u = queue[qh++];
        order[emitted++] = u;
        for (struct wedge *e = g->adj[u]; e; e = e->next)
            if (--indeg[e->to] == 0) queue[qt++] = e->to;
    }
    free(indeg);
    free(queue);
    return emitted;
}

int main(void) {
    /* DAG: 5->2, 5->0, 4->0, 4->1, 2->3, 3->1 (klasik CLRS ornegi) */
    struct wgraph *g = wgraph_create(6);
    if (!g) return 1;
    wgraph_add_edge(g, 5, 2, 1); wgraph_add_edge(g, 5, 0, 1);
    wgraph_add_edge(g, 4, 0, 1); wgraph_add_edge(g, 4, 1, 1);
    wgraph_add_edge(g, 2, 3, 1); wgraph_add_edge(g, 3, 1, 1);
    int order[6];
    int n = toposort(g, order);
    if (n == g->V) {
        printf("topo order:");
        for (int i = 0; i < n; i++) printf(" %d", order[i]);
        putchar('\n');
    } else {
        printf("cycle detected (emitted %d of %d)\n", n, g->V);
    }
    wgraph_free(g);

    /* dongulu bir graph: 0->1->2->0 */
    struct wgraph *gc = wgraph_create(3);
    if (!gc) return 1;
    wgraph_add_edge(gc, 0, 1, 1); wgraph_add_edge(gc, 1, 2, 1); wgraph_add_edge(gc, 2, 0, 1);
    int o2[3];
    int n2 = toposort(gc, o2);
    printf("cyclic graph: %s (emitted %d of %d)\n",
           n2 == gc->V ? "ordered" : "CYCLE", n2, gc->V);
    wgraph_free(gc);
    return 0;
}
