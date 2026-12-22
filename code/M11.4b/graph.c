/* graph.c - komsuluk-listesi graph. Kenarlar SONA EKLENIR, boylece gezinme
 * sirasi ekleme sirasini izler (ongorulebilir cikti). BFS bir kuyruk (M11.1)
 * ve seviye seviye ziyaret icin bir 'seen' dizisi kullanir; DFS ozyineler, o da
 * 'seen' ile korunur; boylece donguler sonlanir (bunu atlamak klasik bir bug'tir,
 * Bolum 7/Bolum 8). Her ikisi de O(V+E). M11.4b Bolum 5. */
#include "graph.h"
#include <stdlib.h>

struct graph *graph_new(int n)
{
    if (n <= 0) {
        return NULL;
    }
    struct graph *g = malloc(sizeof *g);
    if (g == NULL) {
        return NULL;
    }
    g->n = n;
    g->adj = calloc((size_t)n, sizeof *g->adj);
    if (g->adj == NULL) {
        free(g);
        return NULL;
    }
    return g;
}

bool graph_add_edge(struct graph *g, int u, int v)
{
    if (u < 0 || u >= g->n || v < 0 || v >= g->n) {
        return false;
    }
    struct edge *e = malloc(sizeof *e);
    if (e == NULL) {
        return false;
    }
    e->to = v;
    e->next = NULL;
    struct edge **pp = &g->adj[u];          /* sona ekle -> ekleme sirasi */
    while (*pp != NULL) {
        pp = &(*pp)->next;
    }
    *pp = e;
    return true;
}

bool graph_add_undirected(struct graph *g, int u, int v)
{
    return graph_add_edge(g, u, v) && graph_add_edge(g, v, u);
}

void graph_bfs(const struct graph *g, int start,
               void (*visit)(int, void *), void *ctx)
{
    if (start < 0 || start >= g->n) {
        return;
    }
    bool *seen = calloc((size_t)g->n, sizeof *seen);
    int *queue = malloc((size_t)g->n * sizeof *queue);
    if (seen == NULL || queue == NULL) {
        free(seen);
        free(queue);
        return;
    }
    int head = 0;
    int tail = 0;
    seen[start] = true;
    queue[tail++] = start;
    while (head < tail) {
        int u = queue[head++];
        visit(u, ctx);
        for (const struct edge *e = g->adj[u]; e != NULL; e = e->next) {
            if (!seen[e->to]) {
                seen[e->to] = true;
                queue[tail++] = e->to;
            }
        }
    }
    free(seen);
    free(queue);
}

static void dfs(const struct graph *g, int u, bool *seen,
                void (*visit)(int, void *), void *ctx)
{
    seen[u] = true;
    visit(u, ctx);
    for (const struct edge *e = g->adj[u]; e != NULL; e = e->next) {
        if (!seen[e->to]) {                 /* donguleri sonlandiran koruma */
            dfs(g, e->to, seen, visit, ctx);
        }
    }
}

void graph_dfs(const struct graph *g, int start,
               void (*visit)(int, void *), void *ctx)
{
    if (start < 0 || start >= g->n) {
        return;
    }
    bool *seen = calloc((size_t)g->n, sizeof *seen);
    if (seen == NULL) {
        return;
    }
    dfs(g, start, seen, visit, ctx);
    free(seen);
}

void graph_free(struct graph *g)
{
    if (g == NULL) {
        return;
    }
    for (int v = 0; v < g->n; v++) {
        struct edge *e = g->adj[v];
        while (e != NULL) {
            struct edge *next = e->next;
            free(e);
            e = next;
        }
    }
    free(g->adj);
    free(g);
}
