/* condvar.c - M14.1 Bolum 5: "bir yuklem (predicate) saglanana kadar bekle" icin
 * condition variable'lar.
 *
 * Bir mutex paylasilan durumu korur; bir CONDITION VARIABLE bir thread'in, baska
 * bir thread durumun degismis olabilecegini sinyalleyene kadar uyumasini saglar -
 * busy-waiting olmadan (`while(!ready);` ile CPU yakmadan). Uc demir kural:
 *   1. Her zaman mutex tutarken bekle; pthread_cond_wait atomik olarak unlock +
 *      uyur ve uyaninca yeniden kilitler.
 *   2. Yuklemi HER ZAMAN bir WHILE loop'unda yeniden kontrol et, asla if ile degil:
 *      spurious (sahte) uyanmalar ve kaybolmus/calinmis uyanmalar gercektir (POSIX
 *      izin verir).
 *   3. Sinyal/broadcast'i mutex tutarken (ya da hemen sonrasinda) yap ki uyanma,
 *      tuketicinin yuklem kontrolu ile beklemesi arasinda kaybolmasin.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread condvar.c -o condvar
 */
#include <stdio.h>
#include <pthread.h>

static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  cv = PTHREAD_COND_INITIALIZER;
static int ready = 0;                     /* yuklem (predicate), m ile korunur */
static long payload = 0;

static void *producer(void *arg) {
    (void)arg;
    pthread_mutex_lock(&m);
    payload = 42;                         /* veriyi ready'yi cevirmeden ONCE yayimla */
    ready = 1;
    pthread_cond_signal(&cv);             /* bekleyen bir thread'i uyandir */
    pthread_mutex_unlock(&m);
    return NULL;
}

static void *consumer(void *arg) {
    (void)arg;
    pthread_mutex_lock(&m);
    while (!ready) {                      /* WHILE, if degil: sahte (spurious) uyanmaya karsi koru */
        pthread_cond_wait(&cv, &m);       /* atomik olarak unlock+uyur; uyaninca yeniden kilitler */
    }
    printf("consumer: woke up, payload = %ld\n", payload);
    pthread_mutex_unlock(&m);
    return NULL;
}

int main(void) {
    pthread_t pt, ct;
    pthread_create(&ct, NULL, consumer, NULL);   /* tuketici once wait'e ulasabilir... */
    pthread_create(&pt, NULL, producer, NULL);   /* ...ya da uretici once sinyal verebilir - ikisi de OK */
    pthread_join(pt, NULL);
    pthread_join(ct, NULL);
    printf("main: done (no busy-wait, no lost wakeup)\n");
    return 0;
}
