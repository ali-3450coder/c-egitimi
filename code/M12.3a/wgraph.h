/* wgraph.h — komsuluk listesi olarak agirlikli graph. M11.4b'nin graph veri
 * yapisi, simdi kenar-basi bir tam sayi agirlik tasiyor; boylece bu modulun
 * en-kisa-yol / MST algoritmalarinin optimize edecek bir seyi var. Dugumler
 * 0..V-1. M12.3a. */
#ifndef M12_3A_WGRAPH_H
#define M12_3A_WGRAPH_H

#include <stdbool.h>

struct wedge {
    int           to;
    int           weight;
    struct wedge *next;
};

struct wgraph {
    int            V;
    struct wedge **adj;     /* adj[u] = u'nun cikan-kenar listesinin basi */
};

struct wgraph *wgraph_create(int V);
bool wgraph_add_edge(struct wgraph *g, int from, int to, int weight);   /* yonlu */
bool wgraph_add_undirected(struct wgraph *g, int a, int b, int weight); /* iki yonlu */
void wgraph_free(struct wgraph *g);

#endif /* M12_3A_WGRAPH_H */
