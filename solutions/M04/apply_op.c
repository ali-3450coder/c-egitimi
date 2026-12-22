/* apply_op.c - Sv3 cozumu: bir function-pointer islemini bir dizinin her
 * elemanina yerinde uygula. M04 Bolum 6. */
#include <stdio.h>
#include <stddef.h>

static int square(int x) { return x * x; }
static int negate(int x) { return -x; }

static void modify_in_place(int *arr, size_t n, int (*op)(int))
{
    for (size_t i = 0; i < n; i++) {
        arr[i] = op(arr[i]);
    }
}

static void print_arr(const int *arr, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    putchar('\n');
}

int main(void)
{
    int a[] = {1, 2, 3, 4};
    size_t n = sizeof a / sizeof a[0];

    modify_in_place(a, n, square);
    print_arr(a, n);                 /* 1 4 9 16 */
    modify_in_place(a, n, negate);
    print_arr(a, n);                 /* -1 -4 -9 -16 */
    return 0;
}
