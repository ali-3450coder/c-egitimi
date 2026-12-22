/* multi_indirection.c - pointer'a pointer (int**). Bir fonksiyonun
 * CAGIRANIN pointer'ini ayarlamasi icin (or. bellek ayirip geri vermesi),
 * pointer'IN adresini gecersin. Bu, M04'teki pass-by-value'nun pointer'lara
 * uygulanmis halidir. M05 Bolum 3/Bolum 5. */
#include <stdio.h>
#include <stdlib.h>

/* Basarida yeni dizinin adresini *out'a yazar ve 0 dondurur. */
static int make_array(int **out, size_t n)
{
    int *arr = malloc(n * sizeof *arr);
    if (arr == NULL) {
        return -1;
    }
    for (size_t i = 0; i < n; i++) {
        arr[i] = (int)(i * i);
    }
    *out = arr;             /* yeni pointer'i ** uzerinden geri yaz */
    return 0;
}

int main(void)
{
    int *data = NULL;
    if (make_array(&data, 5) != 0) {
        return 1;
    }
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", data[i]);     /* 0 1 4 9 16 */
    }
    putchar('\n');
    free(data);
    return 0;
}
