/* atomic_counter.c — M14.2 Bolum 5: M14.1'in data race'ine lock-free cozum.
 *
 * M14.1'in race_naive.c'si artislari kaybediyordu cunku duz bir `long` uzerinde
 * `counter++` atomik-olmayan bir load/add/store'dur. Degiskeni `_Atomic` ilan
 * etmek ++'i (ya da atomic_fetch_add'i) TEK, bolunemez bir read-modify-write
 * yapar - mutex yok, kayip guncelleme yok, data race yok (yani duz surumun
 * aksine C11 altinda iyi-tanimli). x86-64'te bu bir `lock` onekli komuta
 * derlenir (atomic_asm.c'ye bak). Varsayilan bellek sirasi seq_cst'tir; saf bir
 * sayac icin onu gevsetebiliriz (relaxed_counter.c).
 *
 * <stdatomic.h> ISO C11'dir - standart C, POSIX DEGIL. (Thread'leri yine
 * pthreads ile olustururuz, tasinabilir gercek-dunya kombinasyonu.)
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread atomic_counter.c -o atomic_counter
 * Yarissiz dogrula: gcc -fsanitize=thread -pthread atomic_counter.c -o ac_tsan
 *                   setarch "$(uname -m)" -R ./ac_tsan
 */
#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>

#define NTHREADS 8
#define PER_THREAD 100000

static _Atomic long counter = 0;          /* race_naive.c'ye gore tek degisiklik */

static void *bump(void *arg) {
    (void)arg;
    for (int i = 0; i < PER_THREAD; i++) {
        atomic_fetch_add(&counter, 1);    /* atomik RMW: bolunemez, kilit nesnesi yok */
    }
    return NULL;
}

int main(void) {
    pthread_t tids[NTHREADS];
    for (int i = 0; i < NTHREADS; i++) pthread_create(&tids[i], NULL, bump, NULL);
    for (int i = 0; i < NTHREADS; i++) pthread_join(tids[i], NULL);

    long expected = (long)NTHREADS * PER_THREAD;
    long got = atomic_load(&counter);
    printf("expected = %ld\n", expected);
    printf("actual   = %ld\n", got);
    printf("%s\n", got == expected ? "OK: lock-free, exact, race-free" : "BUG");
    return 0;
}
