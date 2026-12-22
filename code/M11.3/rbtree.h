/* rbtree.h — bir Kirmizi-Siyah (Red-Black) agac (insert). RB agaclari,
 * yuksekligi O(log n) tutarken guncelleme basina AVL'den DAHA AZ rotasyon
 * yapar (insert'te en fazla 2); C++ std::map/set'in, Java TreeMap'in ve Linux
 * kernel rbtree'sinin arkasinda bu yuzden onlar vardir. Denge, acik
 * yukseklikler yerine dugum renkleri uzerindeki 5 degismezlikle korunur:
 *   1. her dugum KIRMIZI ya da SIYAH'tir
 *   2. kok SIYAH'tir
 *   3. NULL yapraklar SIYAH'tir
 *   4. KIRMIZI bir dugumun yalnizca SIYAH cocuklari olur (ust uste iki kirmizi yok)
 *   5. her kok->yaprak yolunda ayni sayida SIYAH dugum vardir (black-height)
 * Delete meshur sekilde karmasiktir ve burada kavramsal birakildi (tam yeniden
 * dengeleyen delete icin avl.c'ye bak; production RB delete = Linux
 * lib/rbtree.c). M11.3 Bolum 3/Bolum 5. */
#ifndef M11_3_RBTREE_H
#define M11_3_RBTREE_H

#include <stdbool.h>
#include <stddef.h>

enum rb_color { RB_RED, RB_BLACK };

struct rb_node {
    int             key;
    enum rb_color   color;
    struct rb_node *left;
    struct rb_node *right;
    struct rb_node *parent;
};

struct rbtree {
    struct rb_node *root;
    size_t          len;
};

void   rb_init(struct rbtree *t);
bool   rb_insert(struct rbtree *t, int key);   /* OOM'da false; tekrar no-op */
bool   rb_contains(const struct rbtree *t, int key);
bool   rb_valid(const struct rbtree *t);       /* 5 degismezligi kontrol eder */
int    rb_black_height(const struct rbtree *t);
size_t rb_len(const struct rbtree *t);
void   rb_inorder(const struct rbtree *t, void (*visit)(int key, void *ctx), void *ctx);
void   rb_free(struct rbtree *t);

#endif /* M11_3_RBTREE_H */
