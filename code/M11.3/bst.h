/* bst.h — bir Ikili Arama Agaci (Binary Search Tree; int kumesi olarak).
 * Degismezlik (invariant): her dugum icin, sol alt-agactaki tum anahtarlar
 * daha kucuk, sagdakiler daha buyuktur. Bu siralama O(h) arama ve SIRALI bir
 * in-order gezinti verir - ama agac dejenere olursa (bst_degenerate.c) h,
 * O(n)'dir; ileride bu yuzden dengeleriz (avl.c / rbtree.c). M11.3 Bolum 3/Bolum 5. */
#ifndef M11_3_BST_H
#define M11_3_BST_H

#include <stdbool.h>
#include <stddef.h>

struct bst_node {
    int              key;
    struct bst_node *left;
    struct bst_node *right;
};

struct bst {
    struct bst_node *root;
    size_t           len;
};

void   bst_init(struct bst *t);
bool   bst_insert(struct bst *t, int key);     /* OOM'da false; tekrar (dup) no-op */
bool   bst_contains(const struct bst *t, int key);
bool   bst_delete(struct bst *t, int key);     /* yoksa false */
int    bst_height(const struct bst *t);        /* bos icin 0 */
size_t bst_len(const struct bst *t);
void   bst_inorder(const struct bst *t, void (*visit)(int key, void *ctx), void *ctx);
void   bst_free(struct bst *t);

#endif /* M11_3_BST_H */
