/* multidim.c - cok boyutlu diziler ROW-MAJOR (satir-oncelikli) saklanir:
 * a[i][j], base + (i*cols + j) eleman konumundadir. 2D dizi tek bir bitisik
 * bloktur; yerlesimi adreslerle kanitlariz ve gercek bir duz (flat) diziyi
 * row-major formuluyle indeksleriz (tam tanimli). M06 Bolum 3/Bolum 4/Bolum 5. */
#include <stdio.h>
#include <stddef.h>

/* Duz saklanan, mantiksal olarak rows x cols bir matriste row-major eleman
 * erisimi. Indeks olceklemenin assembly'de gorunmesi icin harici linkage (Bolum 5). */
int at(const int *base, size_t cols, size_t i, size_t j)
{
    return base[i * cols + j];        /* asm: base + (i*cols + j)*4 */
}

static long sum_flat(const int *base, size_t n)
{
    long s = 0;
    for (size_t i = 0; i < n; i++) {
        s += base[i];
    }
    return s;
}

int main(void)
{
    int a[2][3] = {{1, 2, 3}, {4, 5, 6}};

    printf("a[1][2] = %d\n", a[1][2]);
    /* bitisik: &a[1][0], &a[0][0]'dan tam 3 int (bir satir) sonradir. */
    printf("&a[0][0]=%p  &a[1][0]=%p  delta=%td bytes (= 3*4)\n",
           (void *)&a[0][0], (void *)&a[1][0],
           (char *)&a[1][0] - (char *)&a[0][0]);

    int flat[6] = {1, 2, 3, 4, 5, 6};
    printf("at(flat, cols=3, i=1, j=2) = %d  (row 1, col 2 -> 6)\n",
           at(flat, 3, 1, 2));
    printf("sum_flat = %ld\n", sum_flat(flat, 6));
    return 0;
}
