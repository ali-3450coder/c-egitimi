/* queue.c - ring-buffer queue. Incelik buyumededir: dolu bir ring "sarilmis"
 * durumdadir, bu yuzden elemanlari mantiksal (head-once) sirada daha buyuk
 * buffer'a kopyalariz, head 0'a sifirlanarak yeniden dogrusallastiririz.
 * M11.1 Bolum 5/Bolum 7. */
#include "queue.h"
#include <stdlib.h>
#include <stdint.h>

void queue_init(struct queue *q)
{
    q->buf   = NULL;
    q->cap   = 0;
    q->head  = 0;
    q->count = 0;
}

bool queue_enqueue(struct queue *q, queue_val v)
{
    if (q->count == q->cap) {
        size_t nc = (q->cap != 0) ? q->cap * 2 : 4;
        if (nc > SIZE_MAX / sizeof *q->buf) {        /* overflow korumasi */
            return false;
        }
        queue_val *nb = malloc(nc * sizeof *nb);
        if (nb == NULL) {
            return false;
        }
        for (size_t i = 0; i < q->count; i++) {       /* yeniden dogrusallastir */
            nb[i] = q->buf[(q->head + i) % q->cap];
        }
        free(q->buf);
        q->buf  = nb;
        q->cap  = nc;
        q->head = 0;
    }
    q->buf[(q->head + q->count) % q->cap] = v;        /* kuyruk = (head+count) */
    q->count++;
    return true;
}

bool queue_dequeue(struct queue *q, queue_val *out)
{
    if (q->count == 0) {
        return false;
    }
    *out = q->buf[q->head];
    q->head = (q->head + 1) % q->cap;                 /* sar */
    q->count--;
    return true;
}

size_t queue_len(const struct queue *q)
{
    return q->count;
}

void queue_free(struct queue *q)
{
    free(q->buf);
    q->buf   = NULL;
    q->cap   = 0;
    q->head  = 0;
    q->count = 0;
}
