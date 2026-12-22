/* uf.c — uf.h icin tanimlar. M12.3a. */
#include "uf.h"
#include <stdlib.h>

bool uf_init(struct uf *u, int n) {
    if (n <= 0) return false;
    u->parent = malloc((size_t)n * sizeof *u->parent);
    u->rnk = calloc((size_t)n, sizeof *u->rnk);
    if (!u->parent || !u->rnk) { free(u->parent); free(u->rnk); return false; }
    for (int i = 0; i < n; i++) u->parent[i] = i;   /* her eleman kendi kumesi */
    u->count = n;
    u->n = n;
    return true;
}

int uf_find(struct uf *u, int x) {
    while (u->parent[x] != x) {
        u->parent[x] = u->parent[u->parent[x]];   /* path halving: sikistir */
        x = u->parent[x];
    }
    return x;
}

bool uf_union(struct uf *u, int a, int b) {
    int ra = uf_find(u, a), rb = uf_find(u, b);
    if (ra == rb) return false;                   /* zaten ayni kumede */
    if (u->rnk[ra] < u->rnk[rb]) { int t = ra; ra = rb; rb = t; }  /* kucugu ekle */
    u->parent[rb] = ra;
    if (u->rnk[ra] == u->rnk[rb]) u->rnk[ra]++;
    u->count--;
    return true;
}

int uf_count(const struct uf *u) { return u->count; }

void uf_free(struct uf *u) {
    free(u->parent);
    free(u->rnk);
    u->parent = NULL;
    u->rnk = NULL;
}
