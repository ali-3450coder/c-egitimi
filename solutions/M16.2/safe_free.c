/* safe_free.c — M16.2 Sv4: en ucuz iki heap-guvenligi aliskanligi, dogru yapilmis.
 *
 * ETIK CERCEVE (Bolum 12): savunmaci muhendislik.
 *
 * Bu modulun bug'larinin cogunu kaynakta olduren, sifir allocator degisikligiyle
 * iki disiplin:
 *
 *   1. FREE(p): nesneyi free et VE isaretciyi tek adimda null yap. NULL bir
 *      isaretci atildir - ikinci bir FREE bir no-op'tur (free(NULL) tanimlidir) ve
 *      bir dangling deref, bir UAF (uaf_hijack.c) yerine temiz bir NULL crash olur.
 *      Bir makro (fonksiyon degil) kullanmak, cagiranin lvalue'suna geri yazmasini saglar.
 *
 *   2. safe_calloc(count, size): tasma-kontrollu dizi tahsisi
 *      (int_overflow_chain.c cozumu). Mevcutsa [C23] ckd_mul'u tercih eder, yoksa
 *      elle bir kontrole geri duser. calloc()'in kendisi zaten bunu yapar - mesele
 *      asla `malloc(count * size)`i elle yazmamaktir.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            safe_free.c -o safe_free            (ASan/UBSan/valgrind altinda temiz)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* [C23] kontrollu-aritmetik header'i, toolchain onu gonderiyorsa (gcc 14+/clang).
 * gcc 13'te <stdckdint.h> YOKTUR, bu yuzden asagida elle bir tasma korumasina
 * geri duseriz. */
#if defined(__has_include)
#  if __has_include(<stdckdint.h>)
#    include <stdckdint.h>
#    define HAVE_CKD 1
#  endif
#endif

/* Tek adimda free et ve null yap. Argumanini bir isaretci-isaretcisi ile bir kez
 * degerlendirir; boylece her lvalue'da guvenlidir. */
#define FREE(p)                    \
    do {                           \
        void **pp_ = (void **)&(p); \
        free(*pp_);                \
        *pp_ = NULL;               \
    } while (0)

/* Tasma-kontrollu dizi tahsisi. Tasmada VEYA tahsis basarisizliginda NULL doner. */
static void *safe_calloc(size_t count, size_t size) {
#ifdef HAVE_CKD
    size_t bytes;
    if (ckd_mul(&bytes, count, size)) {
        return NULL;                       /* [C23] kontrollu carpma tasti */
    }
    return calloc(1, bytes ? bytes : 1);
#else
    if (size != 0 && count > SIZE_MAX / size) {
        return NULL;                       /* elle tasma korumasi */
    }
    return calloc(count, size);            /* calloc zaten kendi ic kontrolunu yapar */
#endif
}

int main(void) {
    /* 1. FREE() double-free'yi ve dangling-kullanimi atil yapar. */
    char *buf = malloc(32);
    if (!buf) { perror("malloc"); return 1; }
    strcpy(buf, "session");
    printf("before FREE : \"%s\"\n", buf);
    FREE(buf);
    printf("after FREE  : ptr is %s\n", buf ? "non-NULL" : "NULL");
    FREE(buf);   /* ikinci FREE: free(NULL) no-op, double-free abort yok */
    printf("second FREE : no-op (safe)\n");

    /* 2. safe_calloc, sarilan dizi boyutunu az-tahsis etmek yerine reddeder. */
    void *arr = safe_calloc(SIZE_MAX / sizeof(int) + 3, sizeof(int));
    printf("safe_calloc(overflowing count): %s\n",
           arr ? "ALLOCATED (bug!)" : "rejected");
    free(arr);

    void *ok = safe_calloc(8, sizeof(int));
    printf("safe_calloc(8, 4): %s\n", ok ? "allocated 32 bytes" : "failed");
    free(ok);
    return 0;
}
