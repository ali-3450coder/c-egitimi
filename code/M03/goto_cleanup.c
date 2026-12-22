/* goto_cleanup.c - TEK mesru goto: tek-cikisli kaynak temizligi (cleanup),
 * Linux kernel'de baskin hata-yonetimi deyimi. Her kaynak, her hata yolunda
 * edinme sirasinin tersinde serbest birakilir, sifir tekrarlanan temizlik
 * kodu ile. M03 Bolum 3/Bolum 5. */
#include <stdio.h>
#include <stdlib.h>

static int process(size_t n)
{
    int rc = -1;            /* basarisiz varsay; yalnizca basarida 0 yap */
    int *a = NULL;
    int *b = NULL;

    a = malloc(n * sizeof *a);
    if (a == NULL) {
        goto out;           /* henuz free edilecek bir sey yok */
    }
    b = malloc(n * sizeof *b);
    if (b == NULL) {
        goto cleanup_a;     /* geri sar: 'a'yi free et */
    }

    for (size_t i = 0; i < n; i++) {
        a[i] = (int)i;
        b[i] = a[i] * 2;
    }
    printf("b[%zu] = %d\n", n - 1, b[n - 1]);
    rc = 0;                 /* basari */

    free(b);
cleanup_a:
    free(a);
out:
    return rc;
}

int main(void)
{
    return process(8);
}
