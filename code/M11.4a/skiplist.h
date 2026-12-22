/* skiplist.h - bir skip list: rastgele secilen seviyelerde ekstra "ekspres
 * serit" ileri isaretcileri olan sirali bir bagli liste. Bir arama seviyeleri
 * asagi iner, buyuk aralanlari atlar; bu da AVL/RB rotasyonlarindan (M11.3)
 * cok daha basit kodla BEKLENEN O(log n) arama/ekleme/silme verir - yeniden
 * dengeleme yok, sadece yazi-tura. Redis sorted set'leri bunu kullanir. Opaque
 * tip. M11.4a Bolum 3/Bolum 5. */
#ifndef M11_4A_SKIPLIST_H
#define M11_4A_SKIPLIST_H

#include <stdbool.h>
#include <stddef.h>

struct skiplist;                      /* opaque */

struct skiplist *sl_new(void);
void             sl_free(struct skiplist *sl);
bool             sl_insert(struct skiplist *sl, int key);   /* OOM'da false; dup no-op */
bool             sl_contains(const struct skiplist *sl, int key);
bool             sl_delete(struct skiplist *sl, int key);
size_t           sl_len(const struct skiplist *sl);
int              sl_level(const struct skiplist *sl);        /* mevcut maks seviye */
void             sl_inorder(const struct skiplist *sl, void (*visit)(int key, void *ctx), void *ctx);

#endif /* M11_4A_SKIPLIST_H */
