/* acq_rel.c — M14.2 Bolum 5: acquire-release "yayinlama" (publish) deseni.
 *
 * Bu, bir mutex'in happens-before kenarinin (M14.1 Bolum 4.3) ALTINDAKI
 * mekanizmadir, dogrudan aciga cikarilmis hali. Uretici bir payload doldurur,
 * sonra bir bayraga RELEASE store yapar. Tuketici bayraga bir dongude ACQUIRE
 * load yapar; bayragi set gordugu anda, release/acquire cifti, ureticinin
 * release store'dan *once* yaptigi her yazmanin acquire load'dan *sonra* gorunur
 * olacagini GARANTI eder. Boylece payload okumasi yarissizdir ve gercek degeri okur.
 *
 * Neden relaxed degil? Bayrakta memory_order_relaxed ile HICBIR siralama
 * garantisi yoktur: tuketici ready==1 gorebilir ama bayat bir payload okuyabilir
 * (ARM/POWER'da gercek bir bug). Acquire/release, mesaj gecirme icin minimum
 * dogru siralamadir; ayrica seq_cst'ten de ucuzdur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread acq_rel.c -o acq_rel
 * Yarissiz dogrula: gcc -fsanitize=thread -pthread acq_rel.c -o ar_tsan
 *                   setarch "$(uname -m)" -R ./ar_tsan
 */
#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>

static long payload = 0;                  /* duz veri, bayrakla yayinlanir */
static atomic_int ready = 0;              /* senkronizasyon bayragi */

static void *producer(void *arg) {
    (void)arg;
    payload = 42;                                          /* 1) veriyi yaz */
    atomic_store_explicit(&ready, 1, memory_order_release);/* 2) RELEASE: yayinla */
    return NULL;
}

static void *consumer(void *arg) {
    (void)arg;
    while (atomic_load_explicit(&ready, memory_order_acquire) == 0) {
        /* ACQUIRE: yayinlanana kadar don. Gercek kodda bir cekirdegi yakmamak
         * icin condvar (M14.1) tercih et; bu don siralamayi gostermek icindir. */
    }
    printf("consumer: ready seen -> payload = %ld (guaranteed 42, not stale)\n", payload);
    return NULL;
}

int main(void) {
    pthread_t pt, ct;
    pthread_create(&ct, NULL, consumer, NULL);
    pthread_create(&pt, NULL, producer, NULL);
    pthread_join(pt, NULL);
    pthread_join(ct, NULL);
    printf("main: acquire-release message passing complete\n");
    return 0;
}
