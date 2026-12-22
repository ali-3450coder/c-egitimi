/* array_decay.c - "diziler ASLINDA pointer'dir" mitini curutur. Bir dizi
 * adi cogu ifadede ilk elemanina bir pointer'a DECAY eder (cozunur), ama
 * pointer DEGILDIR: sizeof ve &arr farki kanitlar. M05 Bolum 4/Bolum 5. */
#include <stdio.h>
#include <stddef.h>

/* Parametre int arr[10] diye yazilsa bile C bunu int *arr'a cevirir; bu
 * yuzden uzunlugu ayrica gecmek zorunludur. Derleyici kaniti icin
 * array_param_naive.c'ye bak. */
static void take_array(int *arr, size_t n)
{
    printf("inside function: sizeof(arr)=%zu (pointer), length n=%zu passed in\n",
           sizeof arr, n);
}

int main(void)
{
    int a[10] = {0};
    int *p = a;             /* decay burada: 'a' &a[0]'a donusur */

    printf("sizeof(a) = %zu  (whole array: 10 x 4 = 40)\n", sizeof a);
    printf("sizeof(p) = %zu  (just a pointer: 8)\n", sizeof p);

    /* 'a' int*'a decay eder -> a+1 sizeof(int)=4 bayt atlar.
       '&a' int(*)[10] tipindedir -> &a+1 tum diziyi = 40 bayt atlar. */
    printf("a   = %p   a+1   = %p   (delta = 4)\n",  (void *)a,  (void *)(a + 1));
    printf("&a  = %p   &a+1  = %p   (delta = 40)\n", (void *)&a, (void *)(&a + 1));

    take_array(a, 10);
    return 0;
}
