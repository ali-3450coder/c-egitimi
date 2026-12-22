/* alignment.c - malloc, HERHANGI bir nesne tipine uygun hizalamayi garanti
 * eder, yani alignof(max_align_t) (x86-64 glibc'de 16). Bundan DAHA GUCLU bir
 * hizalamaya ihtiyacin oldugunda - 64-baytlik bir cache line, SIMD load veya
 * DMA buffer - C11 aligned_alloc(alignment, size) kullan; burada 'alignment'
 * ikinin bir kuvveti ve 'size' onun bir kati olmalidir. M07.1 Bolum 4. [C11] */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

int main(void)
{
    printf("alignof(max_align_t) = %zu\n", _Alignof(max_align_t));

    void *m = malloc(1);
    if (m == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    printf("malloc(1)             addr %% 16 = %lu\n",
           (unsigned long)((uintptr_t)m % 16));
    free(m);

    /* [C11] aligned_alloc: 64-baytlik hizalama, boyut 64'un bir kati. */
    void *c = aligned_alloc(64, 128);
    if (c == NULL) {
        perror("aligned_alloc");
        return EXIT_FAILURE;
    }
    printf("aligned_alloc(64,128) addr %% 64 = %lu\n",
           (unsigned long)((uintptr_t)c % 64));
    free(c);

    return 0;
}
