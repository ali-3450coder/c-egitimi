/* mutex_fix.c - M14.1 Bolum 5: race_naive.c bir mutex ile DUZELTILDI.
 *
 * Bir mutex (MUTual EXclusion lock) read-modify-write'i bir KRITIK BOLGE
 * (CRITICAL SECTION) yapar: ayni anda kilidi en fazla bir thread tutar, boylece
 * artislar artik ic ice gecemez. lock/unlock ayrica happens-before kenarlari
 * kurar; UB'yi asil kaldiran budur - yalnizca "sirayla girmek" degil. Sonuc:
 * toplam kesindir ve tekrarlanabilir, TSan sifir race raporlar.
 *
 * Temiz dogrula: gcc -fsanitize=thread -pthread mutex_fix.c -o mutex_fix
 *               setarch "$(uname -m)" -R ./mutex_fix    # TSan uyarisi yok
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread mutex_fix.c -o mutex_fix
 */
#include <stdio.h>
#include <pthread.h>

#define NTHREADS 8
#define PER_THREAD 100000

static long counter = 0;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;  /* static init: destroy gerekmez */

static void *bump(void *arg) {
    (void)arg;
    for (int i = 0; i < PER_THREAD; i++) {
        pthread_mutex_lock(&lock);        /* kritik bolgeye gir */
        counter++;                        /* artik ozel (exclusive) - ic ice gecme yok */
        pthread_mutex_unlock(&lock);      /* cik; yazmayi yayimlar (publish) */
    }
    return NULL;
}

int main(void) {
    pthread_t tids[NTHREADS];
    for (int i = 0; i < NTHREADS; i++) {
        pthread_create(&tids[i], NULL, bump, NULL);
    }
    for (int i = 0; i < NTHREADS; i++) {
        pthread_join(tids[i], NULL);
    }

    long expected = (long)NTHREADS * PER_THREAD;
    printf("expected = %ld\n", expected);
    printf("actual   = %ld\n", counter);
    printf("%s\n", counter == expected ? "OK: exact, no lost updates" : "BUG");
    return 0;
}
