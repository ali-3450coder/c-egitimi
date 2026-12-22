/* mmap_region.c — malloc'i bsbutun atlayarak, mmap(MAP_ANONYMOUS) ile
 * cekirdekten (kernel) dogrudan sayfa-hizali (page-aligned) bir bolge al.
 * Buyuk tamponlar, arena'lar ve guard-page'li allocator'lar backing depolarini
 * boyle edinir; glibc'de malloc'in kendisi de ~128 KB uzeri istekleri mmap'e
 * yonlendirir ve free'de ayni sekilde cekirdege geri verir. Anonim sayfalar
 * sifirla doludur. [PLATFORM: POSIX / Linux] M07.2 Bolum 3/Bolum 5. */
#define _DEFAULT_SOURCE 1
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/mman.h>

int main(void)
{
    long pg = sysconf(_SC_PAGESIZE);      /* runtime sayfa boyutu, sabit-kodlu degil */
    if (pg <= 0) {
        perror("sysconf");
        return EXIT_FAILURE;
    }
    size_t len = (size_t)pg * 4;          /* 4-sayfalik bir bolge */

    void *region = mmap(NULL, len, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (region == MAP_FAILED) {
        perror("mmap");
        return EXIT_FAILURE;
    }

    unsigned char *p = region;
    printf("page size       = %ld\n", pg);
    printf("region aligned  = %s (addr %% page = %lu)\n",
           ((uintptr_t)region % (uintptr_t)pg) == 0 ? "yes" : "no",
           (unsigned long)((uintptr_t)region % (uintptr_t)pg));
    printf("zero-filled[0]  = %d\n", p[0]);   /* anonim sayfalar sifirlanmistir */

    p[0] = 7;                                  /* tamamen yazilabilir */
    printf("after write[0]  = %d\n", p[0]);

    if (munmap(region, len) != 0) {            /* sayfalari cekirdege geri ver */
        perror("munmap");
        return EXIT_FAILURE;
    }
    return 0;
}
