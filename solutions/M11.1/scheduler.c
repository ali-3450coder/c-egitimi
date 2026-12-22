/* scheduler.c - M11.1 Bolum 11 mini-projesi: timestamp ile anahtarlanmis bir
 * binary MIN-HEAP uzerinde ayrik-olay zamanlayicisi. Olaylar sirasiz eklenir;
 * heap her zaman O(log n)'de EN ERKEN sonraki olayi verir - her timer wheel,
 * event loop ve ayrik-olay simulatorunun cekirdegi. Karsilastirma anahtari
 * timestamp olsun diye kendi kendine yeten (time, id) heap'i. M11.1 Bolum 11. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

struct event {
    long time;
    int  id;
};

struct sched {
    struct event *h;
    size_t        len;
    size_t        cap;
};

static int earlier(struct event a, struct event b)
{
    return a.time < b.time;
}

/* bir olay zamanla; basarida 0, OOM/overflow'da -1. */
static int sched_add(struct sched *s, long time, int id)
{
    if (s->len == s->cap) {
        size_t nc = (s->cap != 0) ? s->cap * 2 : 4;
        if (nc > SIZE_MAX / sizeof *s->h) {
            return -1;
        }
        struct event *tmp = realloc(s->h, nc * sizeof *s->h);
        if (tmp == NULL) {
            return -1;
        }
        s->h   = tmp;
        s->cap = nc;
    }

    size_t i = s->len++;
    s->h[i] = (struct event){ .time = time, .id = id };
    while (i > 0) {                          /* yukari siftle */
        size_t parent = (i - 1) / 2;
        if (!earlier(s->h[i], s->h[parent])) {
            break;
        }
        struct event t = s->h[parent];
        s->h[parent] = s->h[i];
        s->h[i] = t;
        i = parent;
    }
    return 0;
}

/* en erken olayi pop et; basarida 0, bossa -1. */
static int sched_next(struct sched *s, struct event *out)
{
    if (s->len == 0) {
        return -1;
    }
    *out = s->h[0];
    s->h[0] = s->h[--s->len];

    size_t i = 0;
    for (;;) {                              /* asagi siftle */
        size_t left  = 2 * i + 1;
        size_t right = 2 * i + 2;
        size_t best  = i;
        if (left  < s->len && earlier(s->h[left],  s->h[best])) {
            best = left;
        }
        if (right < s->len && earlier(s->h[right], s->h[best])) {
            best = right;
        }
        if (best == i) {
            break;
        }
        struct event t = s->h[i];
        s->h[i] = s->h[best];
        s->h[best] = t;
        i = best;
    }
    return 0;
}

int main(void)
{
    struct sched s = { 0 };

    /* olaylari zaman sirasi DISINDA ekle */
    if (sched_add(&s, 30, 3) != 0 || sched_add(&s, 10, 1) != 0 ||
        sched_add(&s, 20, 2) != 0 || sched_add(&s,  5, 0) != 0) {
        free(s.h);
        return 1;
    }

    struct event e;
    printf("processing in time order:\n");
    while (sched_next(&s, &e) == 0) {
        printf("  t=%ld event#%d\n", e.time, e.id);
    }

    free(s.h);
    return 0;
}
