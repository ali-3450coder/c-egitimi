/* activity.c — dogru yapilan GREEDY: aktivite secimi / aralik cizelgeleme.
 * Karsilikli ortusmeyen en fazla sayida aktivite sec. Greedy kural: uyumlu
 * aktiviteler arasinda her zaman EN ERKEN BITENI al. Bu greedy, bir degis-tokus
 * (exchange) argumaniyla kanitli sekilde optimaldir: en erken bitmek, ondan
 * sonraki her sey icin en fazla yeri birakir. coin_greedy_naive.c ile zitla; orada
 * greedy kural yanlistir - ders su ki "greedy calisir" varsayilan degil,
 * kanitlaman gereken bir TEOREMDIR. O(n log n): bitis zamanina gore sirala,
 * sonra tek lineer supurme. */
#include <stdio.h>
#include <stdlib.h>

struct activity { int start, finish; };

static int cmp_finish(const void *a, const void *b) {
    const struct activity *x = a, *y = b;
    return (x->finish > y->finish) - (x->finish < y->finish);
}

int main(void) {
    struct activity acts[] = {
        {1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9},
        {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16},
    };
    size_t n = sizeof acts / sizeof acts[0];
    qsort(acts, n, sizeof acts[0], cmp_finish);

    int last_finish = -1, count = 0;
    printf("selected: ");
    for (size_t i = 0; i < n; i++)
        if (acts[i].start >= last_finish) {          /* son secimle uyumlu */
            printf("[%d,%d] ", acts[i].start, acts[i].finish);
            last_finish = acts[i].finish;
            count++;
        }
    printf("\ntotal = %d activities\n", count);
    return 0;
}
