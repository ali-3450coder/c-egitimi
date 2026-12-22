/* cache_list_vs_array.c - bitisik depolamanin pointer-chasing'i NEDEN yendigi.
 * Ayni N tam sayi iki sekilde toplanir: bitisik bir dizi (sirali -> cache
 * prefetcher bayilir) vs ayri ayri malloc edilmis node'lardan olusan bir
 * linked list (dagilmis -> her sicramada bir cache miss). Ikisi de islemlerde
 * O(n)'dir, ama liste spatial locality nedeniyle gercek donanimda cok kotu
 * kaybeder (M06 Bolum 9). Oran olculur, iddia edilmez. M11.1 Bolum 9. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct node {
    int          v;
    struct node *next;
};

int main(void)
{
    enum { N = 3000000, REPS = 5 };

    int *arr = malloc((size_t)N * sizeof *arr);
    if (arr == NULL) {
        perror("malloc");
        return 1;
    }

    struct node *head = NULL;
    for (int i = 0; i < N; i++) {
        arr[i] = i & 7;
        struct node *nd = malloc(sizeof *nd);   /* dagilmis ayirmalar */
        if (nd == NULL) {
            perror("malloc");
            return 1;
        }
        nd->v = i & 7;
        nd->next = head;
        head = nd;
    }

    clock_t t0 = clock();
    long s1 = 0;
    for (int r = 0; r < REPS; r++) {
        for (int i = 0; i < N; i++) {
            s1 += arr[i];                       /* sirali dizi toplami */
        }
    }
    clock_t t1 = clock();
    long s2 = 0;
    for (int r = 0; r < REPS; r++) {
        for (struct node *n = head; n != NULL; n = n->next) {
            s2 += n->v;                         /* pointer-chasing liste toplami */
        }
    }
    clock_t t2 = clock();

    double ta = (double)(t1 - t0) / CLOCKS_PER_SEC;
    double tl = (double)(t2 - t1) / CLOCKS_PER_SEC;
    printf("array sum=%ld  time=%.3fs\n", s1, ta);
    printf("list  sum=%ld  time=%.3fs\n", s2, tl);
    printf("list/array slowdown = %.2fx (same O(n); cache locality decides)\n",
           ta > 0 ? tl / ta : 0.0);

    for (struct node *n = head; n != NULL; ) {
        struct node *x = n->next;
        free(n);
        n = x;
    }
    free(arr);
    return 0;
}
