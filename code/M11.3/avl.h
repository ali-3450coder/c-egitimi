/* avl.h — SIRALI HARITA (int anahtar -> int deger) olarak kullanilan bir AVL
 * agaci (yukseklik-dengeli BST). Her insert/delete sonrasi agac doner (rotate);
 * boylece her dugum icin |height(left) - height(right)| <= 1 olur. Bu, yukseklik
 * O(log n) ve dolayisiyla sirali girdide bile O(log n) arama garanti eder (duz
 * bir BST'nin O(n)'e dejenere oldugu yerde). Aralik (range) sorgularini
 * destekler. M11.3 Bolum 3/Bolum 5. */
#ifndef M11_3_AVL_H
#define M11_3_AVL_H

#include <stdbool.h>
#include <stddef.h>

struct avl_node {
    int              key;
    int              value;
    int              height;
    struct avl_node *left;
    struct avl_node *right;
};

struct avl {
    struct avl_node *root;
    size_t           len;
};

void   avl_init(struct avl *t);
bool   avl_set(struct avl *t, int key, int value);   /* ekle/guncelle; OOM'da false */
bool   avl_get(const struct avl *t, int key, int *out);
bool   avl_delete(struct avl *t, int key);           /* yoksa false */
int    avl_height(const struct avl *t);
size_t avl_len(const struct avl *t);
/* lo <= key <= hi olan her (key,value)'yi sirayla ziyaret et */
size_t avl_range(const struct avl *t, int lo, int hi,
                 void (*visit)(int key, int value, void *ctx), void *ctx);
void   avl_inorder(const struct avl *t,
                   void (*visit)(int key, int value, void *ctx), void *ctx);
void   avl_free(struct avl *t);

#endif /* M11_3_AVL_H */
