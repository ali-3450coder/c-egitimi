/* pqheap.h — (key, vertex) ciftlerinden ikili bir MIN-heap. M11.1 Bolum 5'in
 * duz-dizi heap'i, burada bir 'long' uzaklikla anahtarlanir; boylece Dijkstra ve
 * Prim her zaman en yakin sinir (frontier) dugumunu O(log n)'de cikarabilir.
 * decrease-key yerine tembel silme (lazy deletion; kopyalari push et, pop'ta
 * bayat olanlari atla) kullaniriz - daha basit ve yeterince hizli. M12.3a. */
#ifndef M12_3A_PQHEAP_H
#define M12_3A_PQHEAP_H

#include <stdbool.h>
#include <stddef.h>

struct pqitem { long key; int vertex; };
struct pqheap { struct pqitem *data; size_t len, cap; };

void   pqheap_init(struct pqheap *h);
bool   pqheap_push(struct pqheap *h, long key, int vertex);
bool   pqheap_pop_min(struct pqheap *h, struct pqitem *out);
size_t pqheap_len(const struct pqheap *h);
void   pqheap_free(struct pqheap *h);

#endif /* M12_3A_PQHEAP_H */
