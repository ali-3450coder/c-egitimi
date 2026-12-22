/* guard_pages.c — Sv4 cozumu: bir pool overflow'unu DONANIMDA guard page ile yakala.
 *
 * En guclu allocator sertlestirmesi kontrol etmek zorunda oldugun bir canary
 * degil, MMU'nun reddettigi bir sayfadir: kullanilabilir bolgenin hemen ardina
 * bir PROT_NONE guard page koy; boylece sonun bir bayt otesine her yazma aninda
 * fault verir - metadata yok, kontrol yok, deterministik. Electric Fence /
 * ASan'in redzone'lari ve bircok sertlestirilmis allocator tamponlari boyle
 * sinirlar. M07.2 (mmap), M13.2 (sigaction/siglongjmp), M16.4 (defense-in-depth)
 * koprusu.
 *
 * ETIK CERCEVE (Bolum 12): yerel, kontrollu, benign - fault yakalanir ve
 * raporlanir, surec kurtulur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            guard_pages.c -o guard_pages    [PLATFORM: Linux/POSIX] */
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <setjmp.h>
#include <unistd.h>
#include <sys/mman.h>

static sigjmp_buf g_recover;

/* Async-signal-safe: handler'dan yalnizca siglongjmp yap (M13.2 disiplini). */
static void on_segv(int sig)
{
    (void)sig;
    siglongjmp(g_recover, 1);
}

int main(void)
{
    size_t page = (size_t)sysconf(_SC_PAGESIZE);

    /* Iki sayfa: [ kullanilabilir bolge ][ guard ]. */
    unsigned char *region = mmap(NULL, 2 * page, PROT_READ | PROT_WRITE,
                                 MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (region == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
    /* Guard'i kur: ikinci sayfa dokunulamaz olur. */
    if (mprotect(region + page, page, PROT_NONE) != 0) {
        perror("mprotect");
        munmap(region, 2 * page);
        return 1;
    }

    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_segv;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGSEGV, &sa, NULL) != 0) {
        perror("sigaction");
        munmap(region, 2 * page);
        return 1;
    }

    /* Kullanilabilir sayfanin tam sonundaki sinir-ici yazmalar sorunsuzdur. */
    region[page - 1] = 0x41;
    printf("[1] in-bounds write at region[%zu] OK\n", page - 1);

    if (sigsetjmp(g_recover, 1) == 0) {
        /* Kullanilabilir bolgenin bir bayt otesi guard page'e duser -> SIGSEGV. */
        printf("[2] writing one byte past the region (guard page)...\n");
        region[page] = 0x42;                 /* fault verir */
        printf("    (unreachable: the MMU should have trapped this)\n");
    } else {
        printf("[3] GUARD PAGE caught the overflow: SIGSEGV trapped, recovered\n");
    }

    munmap(region, 2 * page);
    return 0;
}
