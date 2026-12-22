/* generic_reverse.c - Sv3 cozumu: void* + eleman boyutu kullanarak, mem_swap'i
 * yeniden kullanip herhangi bir diziyi yerinde ters cevir. int, double, her
 * sey icin calisir. M05 Bolum 6/Bolum 11. */
#include <stdio.h>
#include <string.h>
#include <stddef.h>

static void mem_swap(void *a, void *b, size_t size)
{
    unsigned char tmp[64];
    if (size > sizeof tmp) {
        return;
    }
    unsigned char *pa = a;
    unsigned char *pb = b;
    memcpy(tmp, pa, size);
    memcpy(pa, pb, size);
    memcpy(pb, tmp, size);
}

static void reverse(void *base, size_t n, size_t size)
{
    unsigned char *p = base;
    for (size_t i = 0; i < n / 2; i++) {
        mem_swap(p + i * size, p + (n - 1 - i) * size, size);
    }
}

int main(void)
{
    int ia[] = {1, 2, 3, 4, 5};
    reverse(ia, 5, sizeof ia[0]);
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", ia[i]);            /* 5 4 3 2 1 */
    }
    putchar('\n');

    double da[] = {1.5, 2.5, 3.5};
    reverse(da, 3, sizeof da[0]);
    for (size_t i = 0; i < 3; i++) {
        printf("%g ", da[i]);            /* 3.5 2.5 1.5 */
    }
    putchar('\n');
    return 0;
}
