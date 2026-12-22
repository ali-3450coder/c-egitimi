/* trie.c - trie implementasyonu. Her dugum 26 cocuk isaretcisi (a-z) ve bir
 * kelime-sonu bayragi tutar. Insert yolu gezer/olusturur; prefix sorgulari
 * prefix dugumune iner ve ardindan alt-agaci DFS ile gezer (cocuklar a..z
 * ziyaret edildigi icin sirali). Bellek maliyetine dikkat: seyrek veri icin
 * bile dugum basina 26 isaretci (Bolum 8 bellek patlamasi). M11.4a Bolum 5. */
#include "trie.h"
#include <stdlib.h>
#include <string.h>

#define ALPHA 26

struct trie_node {
    struct trie_node *child[ALPHA];
    bool              is_word;
};

struct trie {
    struct trie_node *root;
    size_t            count;
};

static struct trie_node *node_new(void)
{
    return calloc(1, sizeof(struct trie_node));   /* tum cocuklar NULL, is_word false */
}

struct trie *trie_new(void)
{
    struct trie *t = malloc(sizeof *t);
    if (t == NULL) {
        return NULL;
    }
    t->root = node_new();
    if (t->root == NULL) {
        free(t);
        return NULL;
    }
    t->count = 0;
    return t;
}

bool trie_insert(struct trie *t, const char *word)
{
    struct trie_node *n = t->root;
    for (const char *p = word; *p != '\0'; p++) {
        if (*p < 'a' || *p > 'z') {
            return false;                          /* yalnizca kucuk harf a-z */
        }
        int i = *p - 'a';
        if (n->child[i] == NULL) {
            n->child[i] = node_new();
            if (n->child[i] == NULL) {
                return false;                      /* OOM (kismi yol tutulur; trie_free serbest birakir) */
            }
        }
        n = n->child[i];
    }
    if (!n->is_word) {
        n->is_word = true;
        t->count++;
    }
    return true;
}

static const struct trie_node *descend(const struct trie_node *n, const char *s)
{
    for (const char *p = s; *p != '\0'; p++) {
        if (*p < 'a' || *p > 'z') {
            return NULL;
        }
        n = n->child[*p - 'a'];
        if (n == NULL) {
            return NULL;
        }
    }
    return n;
}

bool trie_search(const struct trie *t, const char *word)
{
    const struct trie_node *n = descend(t->root, word);
    return n != NULL && n->is_word;
}

static size_t count_words(const struct trie_node *n)
{
    if (n == NULL) {
        return 0;
    }
    size_t c = n->is_word ? 1 : 0;
    for (int i = 0; i < ALPHA; i++) {
        c += count_words(n->child[i]);
    }
    return c;
}

size_t trie_prefix_count(const struct trie *t, const char *prefix)
{
    return count_words(descend(t->root, prefix));
}

size_t trie_count(const struct trie *t)
{
    return t->count;
}

static void walk(const struct trie_node *n, char *buf, size_t depth,
                 void (*visit)(const char *, void *), void *ctx)
{
    if (n == NULL) {
        return;
    }
    if (n->is_word) {
        buf[depth] = '\0';
        visit(buf, ctx);
    }
    for (int i = 0; i < ALPHA; i++) {              /* a..z -> sirali duzen */
        if (n->child[i] != NULL) {
            buf[depth] = (char)('a' + i);
            walk(n->child[i], buf, depth + 1, visit, ctx);
        }
    }
}

void trie_walk_prefix(const struct trie *t, const char *prefix,
                      void (*visit)(const char *, void *), void *ctx)
{
    const struct trie_node *n = descend(t->root, prefix);
    if (n == NULL) {
        return;
    }
    char buf[256];
    size_t plen = strlen(prefix);
    if (plen >= sizeof buf) {
        return;                                    /* prefix buffer icin cok uzun */
    }
    memcpy(buf, prefix, plen);
    walk(n, buf, plen, visit, ctx);
}

static void free_subtree(struct trie_node *n)
{
    if (n == NULL) {
        return;
    }
    for (int i = 0; i < ALPHA; i++) {
        free_subtree(n->child[i]);
    }
    free(n);
}

void trie_free(struct trie *t)
{
    if (t == NULL) {
        return;
    }
    free_subtree(t->root);
    free(t);
}
