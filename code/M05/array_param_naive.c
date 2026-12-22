/* array_param_naive.c - NAIF. int arr[10]'u parametre olarak yazmak bir
 * tuzaktir: C bunu int *arr'a cevirir, dolayisiyla sizeof(arr) POINTER
 * boyutudur, 10*sizeof(int) degil. -Wsizeof-array-argument (-Wall icinde)
 * uyarir; taniyi yakalamak icin -Werror OLMADAN derlendi. Cozum: uzunlugu
 * ayrica gec (array_decay.c). M05 Bolum 4/Bolum 7. */
#include <stdio.h>
#include <stddef.h>

static size_t wrong_size(int arr[10])
{
    return sizeof arr;      /* [uyari] -Wsizeof-array-argument: bu sizeof(int*) */
}

int main(void)
{
    int a[10] = {0};
    printf("wrong_size reports %zu (pointer size, not 40)\n", wrong_size(a));
    return 0;
}
