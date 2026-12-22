/* pqueue.c - binary min-heap. push ekler sonra YUKARI siftler; pop_min koku
 * alir, son elemani koke tasir, sonra ASAGI siftler. Ikisi de heap ozelligini
 * O(log n)'de (agac yuksekligi) geri yukler. M11.1 Bolum 5. */
#include "pqueue.h"
#include <stdlib.h>
#include <stdint.h>

void pqueue_init(struct pqueue *p)
{
    p->data = NULL;
    p->len  = 0;
    p->cap  = 0;
}

static void swap(pq_val *a, pq_val *b)
{
    pq_val t = *a;
    *a = *b;
    *b = t;
}

bool pqueue_push(struct pqueue *p, pq_val v)
{
    if (p->len == p->cap) {
        size_t nc = (p->cap != 0) ? p->cap * 2 : 4;
        if (nc > SIZE_MAX / sizeof *p->data) {
            return false;
        }
        pq_val *tmp = realloc(p->data, nc * sizeof *p->data);
        if (tmp == NULL) {
            return false;
        }
        p->data = tmp;
        p->cap  = nc;
    }

    size_t i = p->len++;
    p->data[i] = v;
    while (i > 0) {                       /* yukari siftle */
        size_t parent = (i - 1) / 2;
        if (p->data[parent] <= p->data[i]) {
            break;                       /* heap ozelligi geri yuklendi */
        }
        swap(&p->data[parent], &p->data[i]);
        i = parent;
    }
    return true;
}

bool pqueue_pop_min(struct pqueue *p, pq_val *out)
{
    if (p->len == 0) {
        return false;
    }
    *out = p->data[0];
    p->data[0] = p->data[--p->len];      /* son eleman koke */

    size_t i = 0;
    for (;;) {                           /* asagi siftle */
        size_t left  = 2 * i + 1;
        size_t right = 2 * i + 2;
        size_t small = i;
        if (left  < p->len && p->data[left]  < p->data[small]) {
            small = left;
        }
        if (right < p->len && p->data[right] < p->data[small]) {
            small = right;
        }
        if (small == i) {
            break;
        }
        swap(&p->data[i], &p->data[small]);
        i = small;
    }
    return true;
}

size_t pqueue_len(const struct pqueue *p)
{
    return p->len;
}

void pqueue_free(struct pqueue *p)
{
    free(p->data);
    p->data = NULL;
    p->len  = 0;
    p->cap  = 0;
}
