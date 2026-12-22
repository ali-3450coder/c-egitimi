/* avl.c — AVL implementasyonu. Insert/delete asagi dogru ozyineler, sonra geri
 * donerken yeniden dengeler: yuksekligi guncelle, denge faktorunu kontrol et,
 * ve dort rotasyondan birini uygula (LL, RR, LR, RL). Tek ya da cift bir
 * rotasyon degismezligi O(1)'de geri getirir; boylece tum islem O(log n)
 * kalir. M11.3 Bolum 4/Bolum 5. */
#include "avl.h"
#include <stdlib.h>

void avl_init(struct avl *t)
{
    t->root = NULL;
    t->len  = 0;
}

static int node_h(const struct avl_node *n)
{
    return (n != NULL) ? n->height : 0;
}

static int balance(const struct avl_node *n)
{
    return (n != NULL) ? node_h(n->left) - node_h(n->right) : 0;
}

static void update_h(struct avl_node *n)
{
    int l = node_h(n->left);
    int r = node_h(n->right);
    n->height = 1 + (l > r ? l : r);
}

static struct avl_node *rot_right(struct avl_node *y)
{
    struct avl_node *x = y->left;
    y->left = x->right;
    x->right = y;
    update_h(y);                    /* once y (artik daha asagida), sonra x */
    update_h(x);
    return x;                       /* yeni alt-agac koku */
}

static struct avl_node *rot_left(struct avl_node *x)
{
    struct avl_node *y = x->right;
    x->right = y->left;
    y->left = x;
    update_h(x);
    update_h(y);
    return y;
}

static struct avl_node *rebalance(struct avl_node *n)
{
    update_h(n);
    int b = balance(n);
    if (b > 1) {                              /* sol-agir */
        if (balance(n->left) < 0) {
            n->left = rot_left(n->left);     /* LR */
        }
        return rot_right(n);                  /* LL */
    }
    if (b < -1) {                             /* sag-agir */
        if (balance(n->right) > 0) {
            n->right = rot_right(n->right);  /* RL */
        }
        return rot_left(n);                   /* RR */
    }
    return n;
}

static struct avl_node *node_new(int key, int value, bool *ok)
{
    struct avl_node *n = malloc(sizeof *n);
    if (n == NULL) {
        *ok = false;
        return NULL;
    }
    n->key = key;
    n->value = value;
    n->height = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

static struct avl_node *ins(struct avl_node *n, int key, int value,
                            bool *ok, size_t *len)
{
    if (n == NULL) {
        struct avl_node *nn = node_new(key, value, ok);
        if (nn != NULL) {
            (*len)++;
        }
        return nn;
    }
    if (key < n->key) {
        n->left = ins(n->left, key, value, ok, len);
    } else if (key > n->key) {
        n->right = ins(n->right, key, value, ok, len);
    } else {
        n->value = value;                     /* mevcut olani guncelle */
        return n;
    }
    if (!*ok) {
        return n;                             /* OOM: yeniden dengelemeyi durdur */
    }
    return rebalance(n);
}

bool avl_set(struct avl *t, int key, int value)
{
    bool ok = true;
    t->root = ins(t->root, key, value, &ok, &t->len);
    return ok;
}

bool avl_get(const struct avl *t, int key, int *out)
{
    for (struct avl_node *n = t->root; n != NULL; ) {
        if (key < n->key) {
            n = n->left;
        } else if (key > n->key) {
            n = n->right;
        } else {
            *out = n->value;
            return true;
        }
    }
    return false;
}

static struct avl_node *min_node(struct avl_node *n)
{
    while (n->left != NULL) {
        n = n->left;
    }
    return n;
}

static struct avl_node *del(struct avl_node *n, int key,
                            bool *found, size_t *len)
{
    if (n == NULL) {
        return NULL;
    }
    if (key < n->key) {
        n->left = del(n->left, key, found, len);
    } else if (key > n->key) {
        n->right = del(n->right, key, found, len);
    } else if (n->left == NULL || n->right == NULL) {
        *found = true;
        (*len)--;
        struct avl_node *child = (n->left != NULL) ? n->left : n->right;
        free(n);
        return child;                         /* NULL olabilir; cagiran yeniden dengeler */
    } else {
        struct avl_node *s = min_node(n->right);
        n->key = s->key;
        n->value = s->value;
        n->right = del(n->right, s->key, found, len);  /* ardili kaldirir */
    }
    return rebalance(n);
}

bool avl_delete(struct avl *t, int key)
{
    bool found = false;
    t->root = del(t->root, key, &found, &t->len);
    return found;
}

int avl_height(const struct avl *t)
{
    return node_h(t->root);
}

size_t avl_len(const struct avl *t)
{
    return t->len;
}

static void range(const struct avl_node *n, int lo, int hi,
                  void (*visit)(int, int, void *), void *ctx, size_t *cnt)
{
    if (n == NULL) {
        return;
    }
    if (n->key > lo) {
        range(n->left, lo, hi, visit, ctx, cnt);    /* solu buda */
    }
    if (n->key >= lo && n->key <= hi) {
        visit(n->key, n->value, ctx);
        (*cnt)++;
    }
    if (n->key < hi) {
        range(n->right, lo, hi, visit, ctx, cnt);   /* sagi buda */
    }
}

size_t avl_range(const struct avl *t, int lo, int hi,
                 void (*visit)(int, int, void *), void *ctx)
{
    size_t cnt = 0;
    range(t->root, lo, hi, visit, ctx, &cnt);
    return cnt;
}

static void inorder(const struct avl_node *n,
                    void (*visit)(int, int, void *), void *ctx)
{
    if (n == NULL) {
        return;
    }
    inorder(n->left, visit, ctx);
    visit(n->key, n->value, ctx);
    inorder(n->right, visit, ctx);
}

void avl_inorder(const struct avl *t,
                 void (*visit)(int, int, void *), void *ctx)
{
    inorder(t->root, visit, ctx);
}

static void free_subtree(struct avl_node *n)
{
    if (n == NULL) {
        return;
    }
    free_subtree(n->left);
    free_subtree(n->right);
    free(n);
}

void avl_free(struct avl *t)
{
    free_subtree(t->root);
    t->root = NULL;
    t->len  = 0;
}
