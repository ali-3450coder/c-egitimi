/* bst.c — BST implementasyonu. Insert/search/delete bir isaretci-isaretcisi
 * (pointer-to-pointer) gezintisi kullanir (M11.1 idiomu); boylece ebeveyn bag
 * guncellemesi kendiliginden dogar. Delete uc klasik vakayi ele alir: yaprak,
 * tek cocuk, iki cocuk (anahtari in-order ardilla degistir, sonra o ardili
 * kaldir). M11.3 Bolum 5. */
#include "bst.h"
#include <stdlib.h>

void bst_init(struct bst *t)
{
    t->root = NULL;
    t->len  = 0;
}

static struct bst_node *node_new(int key)
{
    struct bst_node *n = malloc(sizeof *n);
    if (n != NULL) {
        n->key = key;
        n->left = NULL;
        n->right = NULL;
    }
    return n;
}

bool bst_insert(struct bst *t, int key)
{
    struct bst_node **link = &t->root;
    while (*link != NULL) {
        if (key < (*link)->key) {
            link = &(*link)->left;
        } else if (key > (*link)->key) {
            link = &(*link)->right;
        } else {
            return true;                       /* zaten mevcut (kume semantigi) */
        }
    }
    struct bst_node *n = node_new(key);
    if (n == NULL) {
        return false;
    }
    *link = n;
    t->len++;
    return true;
}

bool bst_contains(const struct bst *t, int key)
{
    for (struct bst_node *n = t->root; n != NULL; ) {
        if (key < n->key) {
            n = n->left;
        } else if (key > n->key) {
            n = n->right;
        } else {
            return true;
        }
    }
    return false;
}

bool bst_delete(struct bst *t, int key)
{
    struct bst_node **link = &t->root;
    while (*link != NULL && (*link)->key != key) {
        link = (key < (*link)->key) ? &(*link)->left : &(*link)->right;
    }
    if (*link == NULL) {
        return false;
    }

    struct bst_node *n = *link;
    if (n->left != NULL && n->right != NULL) {
        /* iki cocuk: in-order ardil (sag alt-agacin min'i) ile degistir */
        struct bst_node **succ = &n->right;
        while ((*succ)->left != NULL) {
            succ = &(*succ)->left;
        }
        struct bst_node *s = *succ;
        n->key = s->key;                       /* ardilin anahtarini yukari kopyala */
        *succ = s->right;                      /* ardilin sol cocugu yoktur */
        free(s);
    } else {
        *link = (n->left != NULL) ? n->left : n->right;   /* 0 ya da 1 cocuk */
        free(n);
    }
    t->len--;
    return true;
}

static int height(const struct bst_node *n)
{
    if (n == NULL) {
        return 0;
    }
    int l = height(n->left);
    int r = height(n->right);
    return 1 + (l > r ? l : r);
}

int bst_height(const struct bst *t)
{
    return height(t->root);
}

size_t bst_len(const struct bst *t)
{
    return t->len;
}

static void inorder(const struct bst_node *n, void (*visit)(int, void *), void *ctx)
{
    if (n == NULL) {
        return;
    }
    inorder(n->left, visit, ctx);
    visit(n->key, ctx);
    inorder(n->right, visit, ctx);
}

void bst_inorder(const struct bst *t, void (*visit)(int, void *), void *ctx)
{
    inorder(t->root, visit, ctx);
}

static void free_subtree(struct bst_node *n)
{
    if (n == NULL) {
        return;
    }
    free_subtree(n->left);                     /* post-order: once cocuklar */
    free_subtree(n->right);
    free(n);
}

void bst_free(struct bst *t)
{
    free_subtree(t->root);
    t->root = NULL;
    t->len  = 0;
}
