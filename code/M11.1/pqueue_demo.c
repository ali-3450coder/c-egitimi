/* pqueue_demo.c - degerleri SIRASIZ push et; pop_min onlari artan sirada
 * vermelidir (heap, yine de minimuma O(1) erisim veren kismi bir siralamadir).
 * M11.1 Bolum 5. */
#include <stdio.h>
#include "pqueue.h"

int main(void)
{
    struct pqueue p;
    pqueue_init(&p);

    int input[] = { 5, 3, 8, 1, 9, 2 };
    for (size_t i = 0; i < sizeof input / sizeof input[0]; i++) {
        if (!pqueue_push(&p, input[i])) {
            pqueue_free(&p);
            return 1;
        }
    }
    printf("pushed 5 3 8 1 9 2 (len=%zu)\n", pqueue_len(&p));

    int v;
    printf("pop_min order:");
    while (pqueue_pop_min(&p, &v)) {
        printf(" %d", v);            /* 1 2 3 5 8 9 */
    }
    putchar('\n');

    pqueue_free(&p);
    return 0;
}
