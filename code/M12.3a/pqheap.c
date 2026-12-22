/* pqheap.c — pqheap.h icin tanimlar. M11.1 pqueue ile ayni sift-up/sift-down,
 * (key,vertex) ciftleri uzerinde. M12.3a. */
#include "pqheap.h"
#include <stdlib.h>

void pqheap_init(struct pqheap *h) {
    h->data = NULL;
    h->len = 0;
    h->cap = 0;
}

static bool grow(struct pqheap *h) {
    size_t nc = h->cap ? h->cap * 2 : 8;
    struct pqitem *nd = realloc(h->data, nc * sizeof *nd);
    if (!nd) return false;
    h->data = nd;
    h->cap = nc;
    return true;
}

bool pqheap_push(struct pqheap *h, long key, int vertex) {
    if (h->len == h->cap && !grow(h)) return false;
    size_t i = h->len++;
    h->data[i].key = key;
    h->data[i].vertex = vertex;
    while (i > 0) {                              /* sift up */
        size_t p = (i - 1) / 2;
        if (h->data[p].key <= h->data[i].key) break;
        struct pqitem t = h->data[p];
        h->data[p] = h->data[i];
        h->data[i] = t;
        i = p;
    }
    return true;
}

bool pqheap_pop_min(struct pqheap *h, struct pqitem *out) {
    if (h->len == 0) return false;
    *out = h->data[0];
    h->data[0] = h->data[--h->len];
    size_t i = 0;
    for (;;) {                                  /* sift down */
        size_t l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < h->len && h->data[l].key < h->data[m].key) m = l;
        if (r < h->len && h->data[r].key < h->data[m].key) m = r;
        if (m == i) break;
        struct pqitem t = h->data[m];
        h->data[m] = h->data[i];
        h->data[i] = t;
        i = m;
    }
    return true;
}

size_t pqheap_len(const struct pqheap *h) { return h->len; }

void pqheap_free(struct pqheap *h) {
    free(h->data);
    h->data = NULL;
    h->len = h->cap = 0;
}
