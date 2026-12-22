/* queue.h - bir RING (dairesel) BUFFER uzerinde FIFO queue: hareketli bir head
 * ve bir count'a sahip bitisik bir dizi. enqueue/dequeue eleman kaydirma
 * olmadan O(1)'dir; indisler modulo ile sarar. Doldugunda buyur (ve yeniden
 * dogrusallastirir). M11.1 Bolum 3/Bolum 5. */
#ifndef M11_1_QUEUE_H
#define M11_1_QUEUE_H

#include <stdbool.h>
#include <stddef.h>

typedef int queue_val;

struct queue {
    queue_val *buf;
    size_t     cap;
    size_t     head;     /* on elemanin indisi */
    size_t     count;    /* eleman sayisi (full/empty belirsizligini onler) */
};

void   queue_init(struct queue *q);
bool   queue_enqueue(struct queue *q, queue_val v);   /* OOM/overflow'da false */
bool   queue_dequeue(struct queue *q, queue_val *out); /* bossa false */
size_t queue_len(const struct queue *q);
void   queue_free(struct queue *q);

#endif /* M11_1_QUEUE_H */
