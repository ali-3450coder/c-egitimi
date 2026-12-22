/* queue_demo.c - bir wrap-around + buyume boyunca FIFO sirasi. enqueue ederiz,
 * birini bosaltiriz, sonra baslangic kapasitesini asacak sekilde enqueue
 * ederiz, boylece ring sarar ve buyur; dequeue sirasi yine de kesin FIFO
 * olmalidir. M11.1 Bolum 5. */
#include <stdio.h>
#include "queue.h"

int main(void)
{
    struct queue q;
    queue_init(&q);

    for (int i = 1; i <= 3; i++) {
        queue_enqueue(&q, i);        /* 1 2 3 */
    }
    int v;
    queue_dequeue(&q, &v);
    printf("dequeue = %d\n", v);     /* 1 */

    for (int i = 4; i <= 6; i++) {
        queue_enqueue(&q, i);        /* wrap + buyumeyi zorlar */
    }

    printf("drain (FIFO):");
    while (queue_dequeue(&q, &v)) {
        printf(" %d", v);            /* 2 3 4 5 6 */
    }
    putchar('\n');

    queue_free(&q);
    return 0;
}
