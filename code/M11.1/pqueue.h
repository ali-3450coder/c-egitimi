/* pqueue.h - duz bir dizide saklanan BINARY MIN-HEAP olarak bir priority queue.
 * Heap ozelligi (parent <= children), bir elemani yukari/asagi "siftleyerek"
 * hem push'un hem pop-min'in O(log n)'de calismasini saglar. Dizi yerlesimi:
 * i indisinin cocuklari 2i+1 ve 2i+2; parent (i-1)/2'dir. M11.1 Bolum 3/Bolum 5. */
#ifndef M11_1_PQUEUE_H
#define M11_1_PQUEUE_H

#include <stdbool.h>
#include <stddef.h>

typedef int pq_val;

struct pqueue {
    pq_val *data;
    size_t  len;
    size_t  cap;
};

void   pqueue_init(struct pqueue *p);
bool   pqueue_push(struct pqueue *p, pq_val v);       /* O(log n); OOM'da false */
bool   pqueue_pop_min(struct pqueue *p, pq_val *out); /* O(log n); bossa false */
size_t pqueue_len(const struct pqueue *p);
void   pqueue_free(struct pqueue *p);

#endif /* M11_1_PQUEUE_H */
