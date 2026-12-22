/* skiplist.c - skip-list implementasyonu. Her dugum rastgele bir seviye alir
 * (geometrik, p=1/2): seviye i, 2^-i olasilikla ortaya cikar; yani ortalama
 * dugumlerin yarisi seviye 1'de, ceyregi seviye 2'de, vb. - aramayi beklenen
 * O(log n) yapan yapinin ta kendisi. Insert/delete her seviyedeki oncul
 * dugumu ('update' dizisi) kaydeder ve araya ekler. M11.4a Bolum 5. */
#include "skiplist.h"
#include <stdlib.h>
#include <limits.h>

#define SL_MAXLEVEL 16

struct sl_node {
    int              key;
    int              level;
    struct sl_node **next;            /* 'level' adet ileri isaretci dizisi */
};

struct skiplist {
    struct sl_node *head;             /* sentinel, key = INT_MIN, SL_MAXLEVEL isaretci */
    int             level;            /* su an kullanimdaki en yuksek seviye */
    size_t          len;
    unsigned        rng;              /* deterministik LCG durumu (tekrar uretilebilir) */
};

static struct sl_node *node_new(int key, int level)
{
    struct sl_node *n = malloc(sizeof *n);
    if (n == NULL) {
        return NULL;
    }
    n->next = calloc((size_t)level, sizeof *n->next);
    if (n->next == NULL) {
        free(n);
        return NULL;
    }
    n->key = key;
    n->level = level;
    return n;
}

struct skiplist *sl_new(void)
{
    struct skiplist *sl = malloc(sizeof *sl);
    if (sl == NULL) {
        return NULL;
    }
    sl->head = node_new(INT_MIN, SL_MAXLEVEL);
    if (sl->head == NULL) {
        free(sl);
        return NULL;
    }
    sl->level = 1;
    sl->len = 0;
    sl->rng = 0x12345u;               /* sabit seed -> tekrar uretilebilir seviyeler */
    return sl;
}

static int random_level(struct skiplist *sl)
{
    int lvl = 1;
    while (lvl < SL_MAXLEVEL) {
        sl->rng = sl->rng * 1103515245u + 12345u;   /* LCG */
        if (((sl->rng >> 16) & 1u) == 0u) {
            break;
        }
        lvl++;
    }
    return lvl;
}

bool sl_insert(struct skiplist *sl, int key)
{
    struct sl_node *update[SL_MAXLEVEL];
    struct sl_node *x = sl->head;
    for (int i = sl->level - 1; i >= 0; i--) {
        while (x->next[i] != NULL && x->next[i]->key < key) {
            x = x->next[i];
        }
        update[i] = x;
    }
    x = x->next[0];
    if (x != NULL && x->key == key) {
        return true;                  /* zaten mevcut */
    }

    int lvl = random_level(sl);
    if (lvl > sl->level) {
        for (int i = sl->level; i < lvl; i++) {
            update[i] = sl->head;
        }
        sl->level = lvl;
    }
    struct sl_node *n = node_new(key, lvl);
    if (n == NULL) {
        return false;
    }
    for (int i = 0; i < lvl; i++) {
        n->next[i] = update[i]->next[i];
        update[i]->next[i] = n;
    }
    sl->len++;
    return true;
}

bool sl_contains(const struct skiplist *sl, int key)
{
    const struct sl_node *x = sl->head;
    for (int i = sl->level - 1; i >= 0; i--) {
        while (x->next[i] != NULL && x->next[i]->key < key) {
            x = x->next[i];
        }
    }
    x = x->next[0];
    return x != NULL && x->key == key;
}

bool sl_delete(struct skiplist *sl, int key)
{
    struct sl_node *update[SL_MAXLEVEL];
    struct sl_node *x = sl->head;
    for (int i = sl->level - 1; i >= 0; i--) {
        while (x->next[i] != NULL && x->next[i]->key < key) {
            x = x->next[i];
        }
        update[i] = x;
    }
    x = x->next[0];
    if (x == NULL || x->key != key) {
        return false;
    }
    for (int i = 0; i < sl->level; i++) {
        if (update[i]->next[i] == x) {
            update[i]->next[i] = x->next[i];
        }
    }
    free(x->next);
    free(x);
    while (sl->level > 1 && sl->head->next[sl->level - 1] == NULL) {
        sl->level--;                  /* ust seviyeler bosaldiysa kucult */
    }
    sl->len--;
    return true;
}

size_t sl_len(const struct skiplist *sl)
{
    return sl->len;
}

int sl_level(const struct skiplist *sl)
{
    return sl->level;
}

void sl_inorder(const struct skiplist *sl, void (*visit)(int, void *), void *ctx)
{
    for (const struct sl_node *n = sl->head->next[0]; n != NULL; n = n->next[0]) {
        visit(n->key, ctx);
    }
}

void sl_free(struct skiplist *sl)
{
    if (sl == NULL) {
        return;
    }
    struct sl_node *n = sl->head;
    while (n != NULL) {
        struct sl_node *next = n->next[0];
        free(n->next);
        free(n);
        n = next;
    }
    free(sl);
}
