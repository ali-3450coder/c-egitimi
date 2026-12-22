/* rbtree.c — ebeveyn isaretcili Red-Black insert (CLRS tarzi, NULL yapraklar
 * SIYAH kabul edilir). Normal bir BST insert'inden sonra yeni dugum KIRMIZI'dir;
 * insert_fixup, degismezlikleri yeniden renklendirme (recolor) ve en fazla iki
 * rotasyonla geri getirir. Bir dogrulayici agaci gezerek ust uste iki kirmizi
 * olmadigini ve black-height'larin esit oldugunu teyit eder. M11.3 Bolum 5. */
#include "rbtree.h"
#include <stdlib.h>

void rb_init(struct rbtree *t)
{
    t->root = NULL;
    t->len  = 0;
}

static void rot_left(struct rbtree *t, struct rb_node *x)
{
    struct rb_node *y = x->right;
    x->right = y->left;
    if (y->left != NULL) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == NULL) {
        t->root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

static void rot_right(struct rbtree *t, struct rb_node *x)
{
    struct rb_node *y = x->left;
    x->left = y->right;
    if (y->right != NULL) {
        y->right->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == NULL) {
        t->root = y;
    } else if (x == x->parent->right) {
        x->parent->right = y;
    } else {
        x->parent->left = y;
    }
    y->right = x;
    x->parent = y;
}

static void insert_fixup(struct rbtree *t, struct rb_node *z)
{
    while (z->parent != NULL && z->parent->color == RB_RED) {
        struct rb_node *gp = z->parent->parent;     /* ebeveyn KIRMIZI -> kok degil -> gp var */
        if (z->parent == gp->left) {
            struct rb_node *uncle = gp->right;
            if (uncle != NULL && uncle->color == RB_RED) {       /* vaka 1: yeniden renklendir */
                z->parent->color = RB_BLACK;
                uncle->color = RB_BLACK;
                gp->color = RB_RED;
                z = gp;
            } else {
                if (z == z->parent->right) {                     /* vaka 2 -> vaka 3 */
                    z = z->parent;
                    rot_left(t, z);
                }
                z->parent->color = RB_BLACK;                     /* vaka 3 */
                gp->color = RB_RED;
                rot_right(t, gp);
            }
        } else {                                                 /* ayna (mirror) */
            struct rb_node *uncle = gp->left;
            if (uncle != NULL && uncle->color == RB_RED) {
                z->parent->color = RB_BLACK;
                uncle->color = RB_BLACK;
                gp->color = RB_RED;
                z = gp;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rot_right(t, z);
                }
                z->parent->color = RB_BLACK;
                gp->color = RB_RED;
                rot_left(t, gp);
            }
        }
    }
    t->root->color = RB_BLACK;                                   /* degismezlik 2 */
}

bool rb_insert(struct rbtree *t, int key)
{
    struct rb_node *parent = NULL;
    struct rb_node *cur = t->root;
    while (cur != NULL) {
        parent = cur;
        if (key < cur->key) {
            cur = cur->left;
        } else if (key > cur->key) {
            cur = cur->right;
        } else {
            return true;                                         /* tekrar: no-op */
        }
    }

    struct rb_node *z = malloc(sizeof *z);
    if (z == NULL) {
        return false;
    }
    z->key = key;
    z->color = RB_RED;                                           /* yeni dugumler KIRMIZI baslar */
    z->left = NULL;
    z->right = NULL;
    z->parent = parent;

    if (parent == NULL) {
        t->root = z;
    } else if (key < parent->key) {
        parent->left = z;
    } else {
        parent->right = z;
    }
    t->len++;

    insert_fixup(t, z);
    return true;
}

bool rb_contains(const struct rbtree *t, int key)
{
    for (struct rb_node *n = t->root; n != NULL; ) {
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

/* black-height'i doner (NULL yapragi sayarak) ya da bir degismezlik ihlal edilirse -1 */
static int check(const struct rb_node *n, bool *ok)
{
    if (n == NULL) {
        return 1;                              /* NULL yaprak SIYAH'tir */
    }
    if (n->color == RB_RED) {                  /* degismezlik 4: kirmizi-kirmizi yok */
        if ((n->left != NULL && n->left->color == RB_RED) ||
            (n->right != NULL && n->right->color == RB_RED)) {
            *ok = false;
        }
    }
    int lb = check(n->left, ok);
    int rb = check(n->right, ok);
    if (lb != rb) {                            /* degismezlik 5: esit black-height */
        *ok = false;
    }
    return lb + (n->color == RB_BLACK ? 1 : 0);
}

bool rb_valid(const struct rbtree *t)
{
    if (t->root != NULL && t->root->color != RB_BLACK) {
        return false;                          /* degismezlik 2 */
    }
    bool ok = true;
    check(t->root, &ok);
    return ok;
}

int rb_black_height(const struct rbtree *t)
{
    bool ok = true;
    return check(t->root, &ok);
}

size_t rb_len(const struct rbtree *t)
{
    return t->len;
}

static void inorder(const struct rb_node *n, void (*visit)(int, void *), void *ctx)
{
    if (n == NULL) {
        return;
    }
    inorder(n->left, visit, ctx);
    visit(n->key, ctx);
    inorder(n->right, visit, ctx);
}

void rb_inorder(const struct rbtree *t, void (*visit)(int, void *), void *ctx)
{
    inorder(t->root, visit, ctx);
}

static void free_subtree(struct rb_node *n)
{
    if (n == NULL) {
        return;
    }
    free_subtree(n->left);
    free_subtree(n->right);
    free(n);
}

void rb_free(struct rbtree *t)
{
    free_subtree(t->root);
    t->root = NULL;
    t->len  = 0;
}
