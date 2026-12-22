/* xmalloc.c — production tahsis yardimcilari. xmalloc/xcalloc hata halinde
 * abort eder; boylece cagiranlar NULL kontrolunu asla unutamaz - OOM'un
 * kurtarilamaz oldugu araclarda (git, bircok parser) bilincli bir politikadir.
 * xcalloc ayrica tasma-kontrollu carpmayi yapar; boylece cok buyuk bir eleman
 * sayisi asla ufak bir tahsise saramaz. M07.1 Bolum 5. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static void *xmalloc(size_t n)
{
    void *p = malloc(n);
    if (p == NULL && n != 0) {       /* n==0 mesru olarak NULL donebilir */
        fprintf(stderr, "fatal: out of memory (%zu bytes)\n", n);
        exit(EXIT_FAILURE);
    }
    return p;
}

/* count*size bayt, sifirlanmis; carpim tasmasinda VEYA OOM'da abort eder. */
static void *xcalloc(size_t count, size_t size)
{
    if (size != 0 && count > SIZE_MAX / size) {   /* tasma korumasi */
        fprintf(stderr, "fatal: allocation size overflow\n");
        exit(EXIT_FAILURE);
    }
    void *p = calloc(count, size);
    if (p == NULL && count != 0 && size != 0) {
        fprintf(stderr, "fatal: out of memory\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

int main(void)
{
    int *a = xmalloc(4 * sizeof *a);
    for (int i = 0; i < 4; i++) {
        a[i] = i + 1;
    }
    printf("xmalloc: %d %d %d %d\n", a[0], a[1], a[2], a[3]);
    free(a);

    int *b = xcalloc(4, sizeof *b);
    printf("xcalloc: %d %d %d %d (zeroed)\n", b[0], b[1], b[2], b[3]);
    free(b);

    return 0;
}
