/* cas_loop.c — M14.2 Bolum 5: compare-and-swap, evrensel lock-free primitif.
 *
 * fetch_add sayaclari kapsar, ama keyfi read-modify-write (mesela "atomik
 * maksimum") COMPARE-EXCHANGE gerektirir: mevcut degeri oku, yenisini hesapla,
 * sonra YALNIZCA deger okudugumuzdan beri degismediyse atomik olarak takas et.
 * Baska bir thread yarisi kazandiysa, compare_exchange taze degeri doner ve
 * yeniden deneriz. Bu CAS dongusu, her lock-free yapinin (stack, kuyruk, sayac)
 * kuruldugu yoldur.
 *
 *   long cur = atomic_load(&m);
 *   while (v > cur && !atomic_compare_exchange_weak(&m, &cur, v)) { }
 *     // basarisizlikta compare_exchange mevcut degeri `cur`e geri yazar,
 *     // boylece dongu kosulu taze veriyle yeniden degerlendirilir.
 *
 * _weak sahte (spurious) basarisiz olabilir (LL/SC ISA'larda daha ucuz), bu
 * yuzden bir dongude OLMALI; _strong olmaz, tek-atislik kullanim icin.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread cas_loop.c -o cas_loop
 * Yarissiz dogrula: gcc -fsanitize=thread -pthread cas_loop.c -o cas_tsan
 *                   setarch "$(uname -m)" -R ./cas_tsan
 */
#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>

#define NTHREADS 8

static _Atomic long maxval = 0;

/* Lock-free atomik maksimum: v mevcut maksimumu asiyorsa yayinla. */
static void atomic_max(_Atomic long *m, long v) {
    long cur = atomic_load_explicit(m, memory_order_relaxed);
    while (v > cur) {
        /* cur->v takas etmeyi dene; biri *m'yi degistirdiyse cur yeni degeri alir */
        if (atomic_compare_exchange_weak_explicit(
                m, &cur, v, memory_order_release, memory_order_relaxed)) {
            break;                          /* yarisi kazandik */
        }
        /* degilse: cur tazelendi; dongu v > cur'i yeniden kontrol eder */
    }
}

static void *worker(void *raw) {
    long base = *(long *)raw;
    for (long i = 0; i < 1000; i++) atomic_max(&maxval, base + i);
    return NULL;
}

int main(void) {
    pthread_t tids[NTHREADS];
    long bases[NTHREADS];
    long expected = 0;
    for (int i = 0; i < NTHREADS; i++) {
        bases[i] = (long)i * 1000;
        long top = bases[i] + 999;
        if (top > expected) expected = top;
        pthread_create(&tids[i], NULL, worker, &bases[i]);
    }
    for (int i = 0; i < NTHREADS; i++) pthread_join(tids[i], NULL);

    long got = atomic_load(&maxval);
    printf("atomic max = %ld (expected %ld) -> %s [lock-free CAS loop]\n",
           got, expected, got == expected ? "OK" : "BUG");
    return 0;
}
