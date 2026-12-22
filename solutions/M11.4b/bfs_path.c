/* bfs_path.c — M11.4b Bolum 11 mini-proje: BFS ile agirliksiz EN KISA YOL. BFS,
 * dugumleri kaynaga olan uzakliga gore ziyaret eder; bu yuzden bir duguma ILK
 * ulasildigi an bir en kisa yol boyuncadir. Arama sirasinda her dugumun
 * ebeveynini kaydederiz, sonra rotayi yeniden kurmak icin ebeveynleri geriye
 * dogru yururuz. Bu; labirent cozme, ag hop-sayimi ve (agirliklarla -> Dijkstra)
 * M12'nin cekirdegidir. graph.c'ye baglanir. M11.4b Bolum 11. */
#include <stdio.h>
#include <stdlib.h>
#include "../../code/M11.4b/graph.h"

/* src'den BFS ile parent[]'i doldur; parent[src]=src, ulasilmayan = -1. 0/-1. */
static int bfs_parents(const struct graph *g, int src, int *parent)
{
    for (int i = 0; i < g->n; i++) {
        parent[i] = -1;
    }
    int *queue = malloc((size_t)g->n * sizeof *queue);
    if (queue == NULL) {
        return -1;
    }
    int head = 0;
    int tail = 0;
    parent[src] = src;
    queue[tail++] = src;
    while (head < tail) {
        int u = queue[head++];
        for (const struct edge *e = g->adj[u]; e != NULL; e = e->next) {
            if (parent[e->to] == -1) {
                parent[e->to] = u;
                queue[tail++] = e->to;
            }
        }
    }
    free(queue);
    return 0;
}

int main(void)
{
    struct graph *g = graph_new(6);
    if (g == NULL) {
        return 1;
    }
    graph_add_undirected(g, 0, 1);
    graph_add_undirected(g, 0, 2);
    graph_add_undirected(g, 1, 3);
    graph_add_undirected(g, 2, 3);
    graph_add_undirected(g, 3, 4);
    graph_add_undirected(g, 4, 5);

    int parent[6];
    if (bfs_parents(g, 0, parent) != 0) {
        graph_free(g);
        return 1;
    }

    int dst = 5;
    if (parent[dst] == -1) {
        printf("no path 0 -> %d\n", dst);
        graph_free(g);
        return 0;
    }

    /* yolu dst..src ebeveynleri izleyerek yeniden kur, sonra ters cevir */
    int path[6];
    int len = 0;
    for (int v = dst; v != 0; v = parent[v]) {
        path[len++] = v;
    }
    path[len++] = 0;

    printf("shortest path 0 -> %d:", dst);
    for (int i = len - 1; i >= 0; i--) {
        printf(" %d", path[i]);
    }
    printf("  (length %d edges)\n", len - 1);

    graph_free(g);
    return 0;
}
