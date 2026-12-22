/* toposort_cycle_naive.c — NAIF / GUVENLIK: dongu kontrolunu UNUTAN topolojik
 * siralama. Kahn algoritmasi bir dongude dogal olarak takilir (o dugumler asla
 * in-degree 0'a ulasmaz), ama bu naif cagiran tum V dugumun yayildigini asla
 * dogrulamaz - yalnizca on-eki doner ve onu gecerli bir sira sanir. Dongulu
 * girdide (mesela guvenilmez veriden dairesel bir build/paket bagimliligi)
 * SESSIZCE EKSIK bir sira uretir; boylece sonraki adimlar imkansiz bir sirada
 * calisir. Bir bagimlilik dongusu boylece sessiz bir mantik/DoS bug'i olur
 * (CWE-674 ailesi; M11.4b dongu tespiti). Cozum: emitted < V oldugunda reddet
 * (toposort.c). */
#include "wgraph.h"
#include <stdio.h>
#include <stdlib.h>

static int toposort_no_check(const struct wgraph *g, int *order) {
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
    /* dairesel bagimlilik: 0->1->2->0 */
    struct wgraph *gc = wgraph_create(3);
    if (!gc) return 1;
    wgraph_add_edge(gc, 0, 1, 1); wgraph_add_edge(gc, 1, 2, 1); wgraph_add_edge(gc, 2, 0, 1);

    int order[3];
    int n = toposort_no_check(gc, order);

    /* NAIF: 'n < V' kontrolu yok -- basarili gibi davran. */
    printf("NAIVE topo order (claims success):");
    for (int i = 0; i < n; i++) printf(" %d", order[i]);
    putchar('\n');
    printf("  emitted %d of %d; the missing %d are trapped in a CYCLE,\n",
           n, gc->V, gc->V - n);
    printf("  but the naive code never checked -> silently broken order.\n");

    wgraph_free(gc);
    return 0;
}
