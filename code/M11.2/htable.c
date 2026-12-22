/* htable.c — ayrik-zincirleme hash tablosu. Tablo her anahtarin bir kopyasina
 * sahiptir (str_dup) ve remove/free'de onu free eder. Yuk faktoru 0.75'i
 * asacak olursa kova dizisi iki katina cikar ve her girdi yeni diziye YENIDEN
 * HASH'LENIR (rehash). Boyut aritmetigi tasma-korumalidir (M02/M07). M11.2 Bolum 5. */
#include "htable.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

struct entry {
    char         *key;
    int           value;
    struct entry *next;
};

struct htable {
    struct entry **buckets;
    size_t         cap;
    size_t         len;
};

static char *str_dup(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (p != NULL) {
        memcpy(p, s, n);
    }
    return p;
}

static uint32_t fnv1a(const char *s)
{
    uint32_t h = 2166136261u;
    for (; *s != '\0'; s++) {
        h ^= (uint32_t)(unsigned char)*s;
        h *= 16777619u;
    }
    return h;
}

struct htable *ht_new(void)
{
    struct htable *h = malloc(sizeof *h);
    if (h == NULL) {
        return NULL;
    }
    h->cap = 8;
    h->len = 0;
    h->buckets = calloc(h->cap, sizeof *h->buckets);
    if (h->buckets == NULL) {
        free(h);
        return NULL;
    }
    return h;
}

static struct entry *find(const struct htable *h, const char *key)
{
    size_t idx = fnv1a(key) % h->cap;
    for (struct entry *e = h->buckets[idx]; e != NULL; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            return e;
        }
    }
    return NULL;
}

static bool resize(struct htable *h, size_t ncap)
{
    struct entry **nb = calloc(ncap, sizeof *nb);
    if (nb == NULL) {
        return false;
    }
    for (size_t i = 0; i < h->cap; i++) {
        struct entry *e = h->buckets[i];
        while (e != NULL) {
            struct entry *next = e->next;
            size_t ni = fnv1a(e->key) % ncap;     /* yeni diziye yeniden hash'le */
            e->next = nb[ni];
            nb[ni] = e;
            e = next;
        }
    }
    free(h->buckets);
    h->buckets = nb;
    h->cap = ncap;
    return true;
}

bool ht_set(struct htable *h, const char *key, int value)
{
    struct entry *e = find(h, key);
    if (e != NULL) {
        e->value = value;                          /* mevcut olani guncelle */
        return true;
    }
    /* yuk faktoru 0.75 == 3/4'u asacaksa buyu */
    if ((h->len + 1) * 4 >= h->cap * 3) {
        if (h->cap > SIZE_MAX / 2) {
            return false;
        }
        if (!resize(h, h->cap * 2)) {
            return false;
        }
    }
    size_t idx = fnv1a(key) % h->cap;
    struct entry *ne = malloc(sizeof *ne);
    if (ne == NULL) {
        return false;
    }
    ne->key = str_dup(key);
    if (ne->key == NULL) {
        free(ne);
        return false;
    }
    ne->value = value;
    ne->next = h->buckets[idx];
    h->buckets[idx] = ne;
    h->len++;
    return true;
}

bool ht_get(const struct htable *h, const char *key, int *out)
{
    struct entry *e = find(h, key);
    if (e == NULL) {
        return false;
    }
    *out = e->value;
    return true;
}

bool ht_remove(struct htable *h, const char *key)
{
    size_t idx = fnv1a(key) % h->cap;
    struct entry **pp = &h->buckets[idx];          /* isaretci-isaretcisi ile unlink */
    while (*pp != NULL) {
        if (strcmp((*pp)->key, key) == 0) {
            struct entry *dead = *pp;
            *pp = dead->next;
            free(dead->key);
            free(dead);
            h->len--;
            return true;
        }
        pp = &(*pp)->next;
    }
    return false;
}

size_t ht_len(const struct htable *h)
{
    return h->len;
}

void ht_free(struct htable *h)
{
    if (h == NULL) {
        return;
    }
    for (size_t i = 0; i < h->cap; i++) {
        struct entry *e = h->buckets[i];
        while (e != NULL) {
            struct entry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    }
    free(h->buckets);
    free(h);
}
