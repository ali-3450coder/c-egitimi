/* htable_oa.c — dogrusal yoklamali (linear probing) acik-adresleme
 * (open-addressing) tablosu. Puf nokta SILME'dir: bir slot'u sadece bosaltmak
 * bir yoklama zincirini keserdi ve sonraki anahtarlar erisilemez olurdu; bunun
 * yerine slot'u MEZAR TASI (tombstone) olarak isaretleriz (uzerinden yine
 * yoklanir ama insert'ler icin yeniden kullanilabilir). Resize yalnizca canli
 * girdilerden yeniden kurar, mezar taslarini atar. Yuk faktoru (canli+mezar)/cap
 * 0.7 altinda tutulur. M11.2 Bolum 5/Bolum 7. */
#include "htable_oa.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

enum slot_state { OA_EMPTY = 0, OA_USED, OA_TOMB };   /* calloc -> EMPTY */

struct oa_entry {
    char           *key;
    int             value;
    enum slot_state state;
};

struct oht {
    struct oa_entry *slots;
    size_t           cap;
    size_t           len;     /* canli girdiler */
    size_t           tombs;   /* mezar taslari */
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

struct oht *oht_new(void)
{
    struct oht *t = malloc(sizeof *t);
    if (t == NULL) {
        return NULL;
    }
    t->cap   = 8;
    t->len   = 0;
    t->tombs = 0;
    t->slots = calloc(t->cap, sizeof *t->slots);   /* tumu OA_EMPTY */
    if (t->slots == NULL) {
        free(t);
        return NULL;
    }
    return t;
}

/* mezar tasi OLMAYAN taze bir slots dizisine ekle (resize/set kullanir). */
static void raw_put(struct oa_entry *slots, size_t cap, char *key, int value)
{
    size_t i = fnv1a(key) % cap;
    while (slots[i].state == OA_USED) {
        i = (i + 1) % cap;                          /* dogrusal yoklama */
    }
    slots[i].key   = key;
    slots[i].value = value;
    slots[i].state = OA_USED;
}

static bool resize(struct oht *t, size_t ncap)
{
    struct oa_entry *ns = calloc(ncap, sizeof *ns);
    if (ns == NULL) {
        return false;
    }
    for (size_t i = 0; i < t->cap; i++) {
        if (t->slots[i].state == OA_USED) {
            raw_put(ns, ncap, t->slots[i].key, t->slots[i].value);  /* anahtar isaretcisini tasi */
        } else if (t->slots[i].state == OA_TOMB) {
            free(t->slots[i].key);                  /* zaten NULL olmali; savunmaci */
        }
    }
    free(t->slots);
    t->slots = ns;
    t->cap   = ncap;
    t->tombs = 0;                                   /* yeniden kurmada atildi */
    return true;
}

bool oht_set(struct oht *t, const char *key, int value)
{
    /* (canli + mezar + 1) / cap 0.7 == 7/10'u asacaksa buyu */
    if ((t->len + t->tombs + 1) * 10 >= t->cap * 7) {
        if (t->cap > SIZE_MAX / 2) {
            return false;
        }
        if (!resize(t, t->cap * 2)) {
            return false;
        }
    }

    size_t i = fnv1a(key) % t->cap;
    size_t first_tomb = SIZE_MAX;
    for (size_t probes = 0; probes < t->cap; probes++) {
        size_t s = (i + probes) % t->cap;
        if (t->slots[s].state == OA_EMPTY) {
            size_t dst = (first_tomb != SIZE_MAX) ? first_tomb : s;
            char *kd = str_dup(key);
            if (kd == NULL) {
                return false;
            }
            t->slots[dst].key   = kd;
            t->slots[dst].value = value;
            t->slots[dst].state = OA_USED;
            t->len++;
            if (dst == first_tomb) {
                t->tombs--;                          /* bir mezar tasini geri kazandi */
            }
            return true;
        }
        if (t->slots[s].state == OA_TOMB) {
            if (first_tomb == SIZE_MAX) {
                first_tomb = s;
            }
        } else if (strcmp(t->slots[s].key, key) == 0) {
            t->slots[s].value = value;               /* mevcut olani guncelle */
            return true;
        }
    }
    return false;                                    /* tablo dolu (resize bunu onler) */
}

bool oht_get(const struct oht *t, const char *key, int *out)
{
    size_t i = fnv1a(key) % t->cap;
    for (size_t probes = 0; probes < t->cap; probes++) {
        size_t s = (i + probes) % t->cap;
        if (t->slots[s].state == OA_EMPTY) {
            return false;                            /* zincir bitti -> yok */
        }
        if (t->slots[s].state == OA_USED &&
            strcmp(t->slots[s].key, key) == 0) {
            *out = t->slots[s].value;
            return true;
        }
        /* OA_TOMB ya da eslesmeyen USED -> yoklamaya devam */
    }
    return false;
}

bool oht_remove(struct oht *t, const char *key)
{
    size_t i = fnv1a(key) % t->cap;
    for (size_t probes = 0; probes < t->cap; probes++) {
        size_t s = (i + probes) % t->cap;
        if (t->slots[s].state == OA_EMPTY) {
            return false;
        }
        if (t->slots[s].state == OA_USED &&
            strcmp(t->slots[s].key, key) == 0) {
            free(t->slots[s].key);
            t->slots[s].key   = NULL;
            t->slots[s].state = OA_TOMB;             /* zinciri butun tut */
            t->len--;
            t->tombs++;
            return true;
        }
    }
    return false;
}

size_t oht_len(const struct oht *t)
{
    return t->len;
}

void oht_free(struct oht *t)
{
    if (t == NULL) {
        return;
    }
    for (size_t i = 0; i < t->cap; i++) {
        if (t->slots[i].state == OA_USED) {
            free(t->slots[i].key);
        }
    }
    free(t->slots);
    free(t);
}
