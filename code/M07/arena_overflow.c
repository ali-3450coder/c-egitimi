/* arena_overflow.c — NAIF / TANIMSIZ DAVRANIS [UB]. Kapasite kontrolunu
 * UNUTAN bir bump allocator. Imlec (cursor) backing tamponunu asinca sonuna
 * kadar isaretci vermeye devam eder, ve yazmalar heap'te devaminda ne varsa
 * bozar. Production arena_alloc (arena.c) burada NULL doner. AddressSanitizer
 * ilk sinir-disi yazmada bir heap-buffer-overflow raporlar. Bunu ASLA urune
 * gonderme. M07.2 Bolum 7. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    size_t cap = 16;
    unsigned char *buf = malloc(cap);
    if (buf == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    size_t used = 0;
    for (int i = 0; i < 4; i++) {
        unsigned char *block = buf + used;   /* 'used + 8 <= cap' kontrolu yok! */
        memset(block, 'A', 8);               /* [UB] used >= cap-8 oldugunda */
        used += 8;                            /* 16B tamponda 4*8 = 32 bayt */
        printf("alloc %d at offset %zu\n", i, used - 8);
    }

    free(buf);
    return 0;
}
