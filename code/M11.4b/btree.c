/* btree.c - minimum derece t olan B-tree (CLRS). Bir dugumde t-1 ile 2t-1
 * arasi anahtar bulunur. Insert asagi inerken gectigi HER dolu cocugu ONCEDEN
 * boler, boylece bir bolme asla yukari dogru zincirlenmez: bir cocuk dolunca
 * (2t-1 anahtar), medyani ebeveyne cikar ve cocuk iki yari-duguma bolunur. Bu,
 * her yapragi ayni derinlikte tutar -> her zaman dengeli. M11.4b Bolum 5. */
#include "btree.h"
#include <stdlib.h>

#define T 3                            /* min derece: max 2T-1=5 anahtar, 2T=6 cocuk */
#define MAXK (2 * T - 1)
#define MAXC (2 * T)

struct bt_node {
    int             n;                 /* anahtar sayisi */
    bool            leaf;
    int             keys[MAXK];
    struct bt_node *child[MAXC];
};

struct btree {
    struct bt_node *root;
    size_t          len;
};

static struct bt_node *node_new(bool leaf)
{
    struct bt_node *x = calloc(1, sizeof *x);   /* anahtarlar/cocuklar sifir */
    if (x != NULL) {
        x->leaf = leaf;
    }
    return x;
}

struct btree *bt_new(void)
{
    struct btree *t = malloc(sizeof *t);
    if (t == NULL) {
        return NULL;
    }
    t->root = node_new(true);
    if (t->root == NULL) {
        free(t);
        return NULL;
    }
    t->len = 0;
    return t;
}

/* dolu olan (2T-1 anahtar) x->child[i]'yi bol; medyan x'e cikar. Tek tahsis
 * yeni kardes z'dir, ilk yapilir; boylece hata durumunda x'e dokunulmaz. */
static bool split_child(struct bt_node *x, int i)
{
    struct bt_node *y = x->child[i];
    struct bt_node *z = node_new(y->leaf);
    if (z == NULL) {
        return false;
    }
    z->n = T - 1;
    for (int j = 0; j < T - 1; j++) {
        z->keys[j] = y->keys[j + T];               /* ust yari anahtarlar z'ye */
    }
    if (!y->leaf) {
        for (int j = 0; j < T; j++) {
            z->child[j] = y->child[j + T];
        }
    }
    y->n = T - 1;
    for (int j = x->n; j >= i + 1; j--) {
        x->child[j + 1] = x->child[j];             /* z icin yer ac */
    }
    x->child[i + 1] = z;
    for (int j = x->n - 1; j >= i; j--) {
        x->keys[j + 1] = x->keys[j];
    }
    x->keys[i] = y->keys[T - 1];                    /* medyan yukari */
    x->n++;
    return true;
}

static bool insert_nonfull(struct bt_node *x, int key, size_t *len)
{
    int i = x->n - 1;
    if (x->leaf) {
        while (i >= 0 && key < x->keys[i]) {
            i--;
        }
        if (i >= 0 && x->keys[i] == key) {
            return true;                            /* kopya (kume) */
        }
        for (int j = x->n - 1; j > i; j--) {
            x->keys[j + 1] = x->keys[j];
        }
        x->keys[i + 1] = key;
        x->n++;
        (*len)++;
        return true;
    }
    while (i >= 0 && key < x->keys[i]) {
        i--;
    }
    if (i >= 0 && x->keys[i] == key) {
        return true;                                /* kopya */
    }
    i++;                                            /* inilecek cocuk index'i */
    if (x->child[i]->n == MAXK) {
        if (!split_child(x, i)) {
            return false;
        }
        if (key == x->keys[i]) {
            return true;                            /* medyan anahtara esit (kopya) */
        }
        if (key > x->keys[i]) {
            i++;
        }
    }
    return insert_nonfull(x->child[i], key, len);
}

bool bt_insert(struct btree *t, int key)
{
    struct bt_node *r = t->root;
    if (r->n == MAXK) {                             /* kok dolu: yuksekligi arttir */
        struct bt_node *s = node_new(false);
        if (s == NULL) {
            return false;
        }
        s->child[0] = r;
        if (!split_child(s, 0)) {
            free(s);                                /* geri al: r degismedi */
            return false;
        }
        t->root = s;
        return insert_nonfull(s, key, &t->len);
    }
    return insert_nonfull(r, key, &t->len);
}

static bool search(const struct bt_node *x, int key)
{
    int i = 0;
    while (i < x->n && key > x->keys[i]) {
        i++;
    }
    if (i < x->n && key == x->keys[i]) {
        return true;
    }
    if (x->leaf) {
        return false;
    }
    return search(x->child[i], key);
}

bool bt_search(const struct btree *t, int key)
{
    return search(t->root, key);
}

int bt_height(const struct btree *t)
{
    int h = 1;
    const struct bt_node *x = t->root;
    while (!x->leaf) {
        x = x->child[0];
        h++;
    }
    return h;
}

size_t bt_len(const struct btree *t)
{
    return t->len;
}

static void inorder(const struct bt_node *x, void (*visit)(int, void *), void *ctx)
{
    for (int i = 0; i < x->n; i++) {
        if (!x->leaf) {
            inorder(x->child[i], visit, ctx);
        }
        visit(x->keys[i], ctx);
    }
    if (!x->leaf) {
        inorder(x->child[x->n], visit, ctx);
    }
}

void bt_inorder(const struct btree *t, void (*visit)(int, void *), void *ctx)
{
    inorder(t->root, visit, ctx);
}

static void free_subtree(struct bt_node *x)
{
    if (!x->leaf) {
        for (int i = 0; i <= x->n; i++) {
            free_subtree(x->child[i]);
        }
    }
    free(x);
}

void bt_free(struct btree *t)
{
    if (t == NULL) {
        return;
    }
    free_subtree(t->root);
    free(t);
}
