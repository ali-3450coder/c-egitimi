/* relaxed_counter.c — M14.2 Bolum 5: memory_order_relaxed ne zaman DOGRUdur.
 *
 * relaxed atomiklik verir (yirtik/kayip guncelleme yok) ama diger bellek
 * islemlerine gore HICBIR siralama vermez. Bu, kimsenin baska okuma/yazmalari
 * gate etmek icin kullanmadigi bir istatistik icin tam da yeterlidir - mesela
 * olaylari saymak; burada yalnizca son toplam onemlidir ve hicbir thread "eger
 * counter>=N ise veri hazir" cikarimini yapmaz. O saf-sayac kullanimi icin
 * relaxed hem dogru HEM daha ucuzdur (gereksiz fence yok).
 *
 * Tuzak (acq_rel.c'ye bak): baska bir thread sayaci baska verinin gorunurlugu
 * icin bir SINYAL olarak kullandigi AN, relaxed YANLISTIR - acquire/release
 * gerekir. Ayrim *degerin ne icin kullanildigidir*, deger degil.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread relaxed_counter.c -o relaxed_counter
 */
#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>

#define NTHREADS 8
#define PER_THREAD 100000

static _Atomic long events = 0;           /* saf istatistik: baska okuma buna bagli degil */

static void *count_events(void *arg) {
    (void)arg;
    for (int i = 0; i < PER_THREAD; i++) {
        atomic_fetch_add_explicit(&events, 1, memory_order_relaxed);  /* atomik, sirasiz */
    }
    return NULL;
}

int main(void) {
    pthread_t tids[NTHREADS];
    for (int i = 0; i < NTHREADS; i++) pthread_create(&tids[i], NULL, count_events, NULL);
    for (int i = 0; i < NTHREADS; i++) pthread_join(tids[i], NULL);

    /* join'in kendisi bir senkronizasyon noktasidir; bu yuzden son relaxed toplam
     * burada tamdir - kayip sayimi olmamasini garanti eden atomikliktir (siralama degil). */
    long expected = (long)NTHREADS * PER_THREAD;
    long got = atomic_load(&events);
    printf("events = %ld (expected %ld) -> %s [relaxed: atomic but unordered]\n",
           got, expected, got == expected ? "OK" : "BUG");
    return 0;
}
