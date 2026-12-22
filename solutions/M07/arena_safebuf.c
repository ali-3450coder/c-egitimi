/* arena_safebuf.c — M07.2 Bolum 11 mini-proje: M07.1 safebuf'in bir arena ile
 * yeniden-desteklenmis hali. Temel fark: bir bump arena bir blogu yerinde
 * yeniden boyutlandiramaz; bu yuzden buyume arena'dan YENI daha buyuk bir blok
 * tahsis eder ve canli baytlari kopyalar; eski blok, arena_reset'in tek
 * seferde geri aldigi olu alan (dead space) olur. Odunlesme (trade-off) acikca
 * ortada - arena O(1) toplu-free ve tahsis-basi sifir defter tutma satin alir,
 * bunun bedeli yerinde realloc yoklugu (buyume olu alan birakir). M07.2 Bolum 11. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "../../code/M07/arena.h"

struct asb {
    struct arena *a;
    char         *data;
    size_t        len;
    size_t        cap;
};

/* Arena'dan daha buyuk bir blok tahsis edip kopyalayarak buyu. 0/-1. */
static int asb_reserve(struct asb *s, size_t extra)
{
    if (extra > SIZE_MAX - s->len) {
        return -1;
    }
    size_t need = s->len + extra;
    if (need <= s->cap) {
        return 0;
    }
    size_t newcap = (s->cap == 0) ? 16 : s->cap;
    while (newcap < need) {
        if (newcap > SIZE_MAX / 2) {
            newcap = need;
            break;
        }
        newcap *= 2;
    }
    char *nb = arena_alloc(s->a, newcap, _Alignof(max_align_t));
    if (nb == NULL) {
        return -1;
    }
    if (s->len > 0) {
        memcpy(nb, s->data, s->len);     /* canli baytlari yeni bloga kopyala */
    }
    s->data = nb;
    s->cap  = newcap;
    return 0;
}

static int asb_append(struct asb *s, const void *src, size_t n)
{
    if (asb_reserve(s, n) != 0) {
        return -1;
    }
    memcpy(s->data + s->len, src, n);
    s->len += n;
    return 0;
}

int main(void)
{
    size_t cap = 256;
    void *backing = malloc(cap);
    if (backing == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    struct arena ar;
    arena_init(&ar, backing, cap);

    struct asb s = { .a = &ar, .data = NULL, .len = 0, .cap = 0 };

    for (int i = 0; i < 12; i++) {           /* 24 bayt -> bir buyumeyi zorlar */
        if (asb_append(&s, "ab", 2) != 0) {
            free(backing);
            return EXIT_FAILURE;
        }
    }
    if (asb_append(&s, "", 1) != 0) {        /* yazdirmak icin NUL */
        free(backing);
        return EXIT_FAILURE;
    }

    printf("len=%zu cap=%zu data='%s' arena_used=%zu (incl dead space)\n",
           s.len - 1, s.cap, s.data, ar.used);

    arena_reset(&ar);                        /* yukaridaki HER blogu free eder, O(1) */
    printf("after arena_reset: used=%zu (all reclaimed)\n", ar.used);

    free(backing);
    return 0;
}
