/* semaphore.c - M14.1 Bolum 5: es zamanliligi sinirlamak icin sayan bir semafor.
 *
 * Bir mutex ikili sahipliktir (tek tutucu). Bir SEMAFOR bir sayacdir: sem_wait
 * azaltir (0'da bloklar), sem_post artirir. N ile ilklendirilince bir bolgeye
 * ayni anda en fazla N thread sokar - tam olarak "baglanti havuzu / hiz
 * sinirlayici" deseni. Bir mutex'in aksine semaforun SAHIBI YOKTUR, yani herhangi
 * bir thread post edebilir: ayni zamanda thread'ler arasi klasik sinyalleme
 * primitifidir.
 *
 * Not: POSIX isimsiz semaforlar (sem_init) pthread'lerden ayri bir olanaktir;
 * sem_* async-signal-safe'dir (M13.2), pthread_mutex degildir.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread semaphore.c -o semaphore
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define NTHREADS 8
#define MAX_CONCURRENT 3                  /* ayni anda yalnizca 3 thread "iceride" */

static sem_t slots;
static pthread_mutex_t io = PTHREAD_MUTEX_INITIALIZER;  /* yalnizca yazdirmalari serilestir */
static int inside = 0;
static int peak = 0;

static void *worker(void *raw) {
    int id = *(int *)raw;
    sem_wait(&slots);                     /* bir slot al (3'u de doluysa bloklar) */

    pthread_mutex_lock(&io);
    inside++;
    if (inside > peak) peak = inside;     /* gozlenen maksimumu izle */
    printf("  worker %d entered (inside=%d)\n", id, inside);
    pthread_mutex_unlock(&io);

    for (volatile int spin = 0; spin < 2000000; spin++) { }  /* isi simule et */

    pthread_mutex_lock(&io);
    inside--;
    pthread_mutex_unlock(&io);

    sem_post(&slots);                     /* slotu bir bekleyen icin serbest birak */
    return NULL;
}

int main(void) {
    if (sem_init(&slots, 0, MAX_CONCURRENT) != 0) {  /* 0 = yalnizca thread'ler arasi paylasimli */
        perror("sem_init");
        return 1;
    }
    pthread_t tids[NTHREADS];
    int ids[NTHREADS];
    for (int i = 0; i < NTHREADS; i++) {
        ids[i] = i;
        pthread_create(&tids[i], NULL, worker, &ids[i]);
    }
    for (int i = 0; i < NTHREADS; i++) {
        pthread_join(tids[i], NULL);
    }
    sem_destroy(&slots);
    printf("main: peak concurrency = %d (cap was %d) -> %s\n",
           peak, MAX_CONCURRENT, peak <= MAX_CONCURRENT ? "OK" : "BUG");
    return 0;
}
