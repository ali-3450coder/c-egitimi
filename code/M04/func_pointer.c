/* func_pointer.c - fonksiyonlarin da adresleri vardir. Bir function pointer,
 * davranisin veri olarak gecirilmesini saglar: callback'lerin (qsort),
 * dispatch table'larin ve M08'in elle yazilmis vtable'larinin temeli.
 * M04 Bolum 3/Bolum 5/Bolum 10. */
#include <stdio.h>
#include <stdlib.h>

/* qsort'un bekledigi tam bicime sahip comparator. (x>y)-(x<y) deyimi,
 * 'return x - y'nin tasma riski olmadan -1/0/+1 uretir. */
static int cmp_int_asc(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* Parametre olarak bir function pointer alir: klasik bir callback. */
static void apply(const int *arr, size_t n, void (*fn)(int))
{
    for (size_t i = 0; i < n; i++) {
        fn(arr[i]);
    }
}

static void print_int(int v)
{
    printf("%d ", v);
}

int main(void)
{
    int a[] = {5, 2, 8, 1, 9, 3};
    size_t n = sizeof a / sizeof a[0];

    qsort(a, n, sizeof a[0], cmp_int_asc);   /* standart-kutuphane callback'i */
    apply(a, n, print_int);
    putchar('\n');
    return 0;
}
