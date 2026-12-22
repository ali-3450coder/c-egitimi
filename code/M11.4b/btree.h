/* btree.h - bir B-tree (int kumesi); her veritabani index'inin ve dosya
 * sisteminin arkasindaki cok-yollu dengeli arama agaci. Her dugum COK sayida
 * anahtar tutar (2t-1'e kadar), boylece agac kisa ve SISMANDIR - tek bir dugum
 * bir disk blokuna ya da cache line'a esler; ikili agacin pointer-chasing'ini
 * (M11.3 Bolum 9) bir avuc blok okumasina donusturur. Her zaman dengeli
 * (yukseklik O(log_t n)); insert dolu dugumleri boler. Delete kavramsal
 * birakildi (bkz. M11.3'teki AVL delete). Opaque. M11.4b Bolum 3/Bolum 5. */
#ifndef M11_4B_BTREE_H
#define M11_4B_BTREE_H

#include <stdbool.h>
#include <stddef.h>

struct btree;                         /* opaque */

struct btree *bt_new(void);
void          bt_free(struct btree *t);
bool          bt_insert(struct btree *t, int key);   /* OOM'da false; kopya no-op */
bool          bt_search(const struct btree *t, int key);
int           bt_height(const struct btree *t);
size_t        bt_len(const struct btree *t);
void          bt_inorder(const struct btree *t, void (*visit)(int key, void *ctx), void *ctx);

#endif /* M11_4B_BTREE_H */
