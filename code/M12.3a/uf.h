/* uf.h — AYRIK-KUME BIRLESIMI (union-find / disjoint-set). {0..n-1}'in ayrik
 * kumelere bolunmesini izler; path compression + union by rank ile "ayni kume mi?"
 * ve "kumeleri birlestir" sorularini neredeyse-O(1) amortized surede (ters-Ackermann
 * alpha(n)) yanitlar. Kruskal MST'sinin (kruskal.c) arkasindaki motor. M12.3a. */
#ifndef M12_3A_UF_H
#define M12_3A_UF_H

#include <stdbool.h>

struct uf {
    int *parent;
    int *rnk;      /* agac yuksekligi ust siniri */
    int  count;    /* ayrik kume sayisi */
    int  n;
};

bool uf_init(struct uf *u, int n);
int  uf_find(struct uf *u, int x);          /* x'in kumesinin temsilcisi */
bool uf_union(struct uf *u, int a, int b);  /* birlestir; zaten birlesikse false */
int  uf_count(const struct uf *u);
void uf_free(struct uf *u);

#endif /* M12_3A_UF_H */
