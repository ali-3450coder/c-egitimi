/* deadlock_naive.c - M14.1 Bolum 7 / Bolum 8 NAIF: klasik ABBA DEADLOCK.
 *
 * KASITLI NAIF. Thread 1 A'yi kilitler sonra B ister; thread 2 B'yi kilitler
 * sonra A ister. Her biri digerinin ihtiyaci olani tutar ve hicbiri birakmaz:
 * dort Coffman kosulunun hepsi saglanir (karsilikli dislama, tut-ve-bekle,
 * on alma yok, dairesel bekleme). Program SONSUZA KADAR ASILIR - crash yok,
 * hata yok, sadece donmus bir surec. Deadlock'u bir hizmet-disi-birakma (DoS)
 * primitifi yapan da budur (Bolum 8).
 *
 * COZUM (bkz. prodcons.c / threadpool.c): kuresel bir KILIT SIRALAMASI dayat -
 * her thread A'yi B'den once alir, asla tersini degil. Dairesel beklemeyi kirmak
 * deadlock'u kirar.
 *
 * Sonlanmasi icin bir timeout altinda gosterilir:
 *   timeout 3 ./deadlock_naive ; echo "exit=$?"   # exit=124 => asildi (olduruldu)
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread deadlock_naive.c -o deadlock_naive
 */
#include <stdio.h>
#include <pthread.h>
#include <time.h>

static pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;

/* Kucuk bir uyku pencereyi genisletir, boylece deadlock guvenilir olur, arada bir degil. */
static void tiny_sleep(void) {
    struct timespec ts = { 0, 50000000L };  /* 50 ms */
    nanosleep(&ts, NULL);
}

static void *t1(void *arg) {
    (void)arg;
    pthread_mutex_lock(&A);                 /* A'yi tut... */
    printf("t1: holds A, wants B\n");
    tiny_sleep();
    pthread_mutex_lock(&B);                 /* ...B'yi bekle (t2 tutuyor) -> sikisti */
    printf("t1: got both (never prints under deadlock)\n");
    pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);
    return NULL;
}

static void *t2(void *arg) {
    (void)arg;
    pthread_mutex_lock(&B);                 /* TERS SIRA: B'yi tut... */
    printf("t2: holds B, wants A\n");
    tiny_sleep();
    pthread_mutex_lock(&A);                 /* ...A'yi bekle (t1 tutuyor) -> sikisti */
    printf("t2: got both (never prints under deadlock)\n");
    pthread_mutex_unlock(&A);
    pthread_mutex_unlock(&B);
    return NULL;
}

int main(void) {
    printf("deadlock_naive: two threads, opposite lock order (ABBA)\n");
    pthread_t a, b;
    pthread_create(&a, NULL, t1, NULL);
    pthread_create(&b, NULL, t2, NULL);
    pthread_join(a, NULL);                  /* asla donmez: surec asilir */
    pthread_join(b, NULL);
    printf("done (unreachable under deadlock)\n");
    return 0;
}
