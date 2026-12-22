/* array_layout.c - bir dizi, elemanlarin BITISIK bir blogudur: &a[i+1] ile
 * &a[i] tam olarak sizeof(eleman) kadar farklidir. Kismi ilkleme geri
 * kalanini sifirla doldurur. M06 Bolum 3/Bolum 5. */
#include <stdio.h>
#include <stddef.h>

int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};

    for (size_t i = 0; i < 5; i++) {
        printf("&a[%zu] = %p   a[%zu] = %d\n", i, (void *)&a[i], i, a[i]);
    }
    printf("delta &a[1]-&a[0] = %td bytes (= sizeof int)\n",
           (char *)&a[1] - (char *)&a[0]);

    /* {1} standarda gore a[0]=1 yapar ve geri kalanini SIFIRLA doldurur. */
    int b[5] = {1};
    printf("b (partial init {1}) = %d %d %d %d %d\n",
           b[0], b[1], b[2], b[3], b[4]);
    return 0;
}
