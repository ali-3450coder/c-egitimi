/* graph.h - KOMSULUK LISTESI olarak yonlu/yonsuz bir graph: her dugum (0..n-1)
 * kendi cikan-kenar bagli listesine sahiptir. Bu, genel iliski yapisidir
 * (bir agac, dongusu olmayan ve tek koku olan bir graph'tir); BFS/DFS, her
 * graph algoritmasinin (M12: en kisa yol, topolojik siralama) uzerine kurdugu
 * iki gezinmedir. struct disa acik (opaque degil) cunku M12/solutions'taki
 * algoritmalar komsuluk uzerinde dogrudan gezmek zorundadir. M11.4b Bolum 3/Bolum 5. */
#ifndef M11_4B_GRAPH_H
#define M11_4B_GRAPH_H

#include <stdbool.h>

struct edge {
    int          to;
    struct edge *next;
};

struct graph {
    int           n;       /* dugumler 0..n-1 */
    struct edge **adj;     /* adj[v] = v'nin cikan-kenar listesinin basi */
};

struct graph *graph_new(int n);
void          graph_free(struct graph *g);
bool          graph_add_edge(struct graph *g, int u, int v);        /* yonlu u->v */
bool          graph_add_undirected(struct graph *g, int u, int v);  /* u<->v */
void          graph_bfs(const struct graph *g, int start,
                        void (*visit)(int v, void *ctx), void *ctx);
void          graph_dfs(const struct graph *g, int start,
                        void (*visit)(int v, void *ctx), void *ctx);

#endif /* M11_4B_GRAPH_H */
