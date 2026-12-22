/* rwlock.c - M14.1 Bolum 5: cogunlukla-okunan paylasilan durum icin reader-writer lock.
 *
 * Duz bir mutex HERKESI serilestirir, sadece gozleyen okuyuculari bile. Bir
 * READ-WRITE LOCK bircok okuyucunun onu ayni anda tutmasina izin verir, ama bir
 * yazar ozel (exclusive) erisim alir (okuyucu yok, baska yazar yok). Tam da
 * okumalarin yazmalardan cok fazla oldugu yerde dogru (konfig tablolari, yonlendirme
 * tablolari, cache'ler).
 *
 * Bilinmeye deger uyari (Bolum 8'i hazirlar): varsayilan glibc rwlock okuyucu-tercihli,
 * yani surekli bir okuyucu akisi bir yazari ACLIGA DUSUREBILIR (starve). Yazmaya-duyarli
 * is yukleri icin pthread_rwlockattr_setkind_np ile
 * PTHREAD_RWLOCK_PREFER_WRITER_NONRECURSIVE talep et.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread rwlock.c -o rwlock
 */
#define _POSIX_C_SOURCE 200809L           /* -std=c17 altinda pthread_rwlock_*'i acar */
#include <stdio.h>
#include <pthread.h>

#define NREADERS 6
#define NWRITERS 2
#define ITERS 5000

static pthread_rwlock_t rw = PTHREAD_RWLOCK_INITIALIZER;
static long shared = 0;                   /* rw ile korunur */

static void *reader(void *raw) {
    long *seen = raw;
    for (int i = 0; i < ITERS; i++) {
        pthread_rwlock_rdlock(&rw);       /* paylasimli: bircok okuyucu es zamanli */
        *seen += shared;                  /* `shared`'a salt-okunur erisim */
        pthread_rwlock_unlock(&rw);
    }
    return NULL;
}

static void *writer(void *arg) {
    (void)arg;
    for (int i = 0; i < ITERS; i++) {
        pthread_rwlock_wrlock(&rw);       /* ozel: baska okuyucu/yazar yok */
        shared++;                         /* `shared`'in degistirildigi tek yer */
        pthread_rwlock_unlock(&rw);
    }
    return NULL;
}

int main(void) {
    pthread_t rt[NREADERS], wt[NWRITERS];
    long seen[NREADERS] = {0};

    for (int i = 0; i < NWRITERS; i++) pthread_create(&wt[i], NULL, writer, NULL);
    for (int i = 0; i < NREADERS; i++) pthread_create(&rt[i], NULL, reader, &seen[i]);

    for (int i = 0; i < NREADERS; i++) pthread_join(rt[i], NULL);
    for (int i = 0; i < NWRITERS; i++) pthread_join(wt[i], NULL);

    printf("final shared = %ld (expected %d), readers ran race-free\n",
           shared, NWRITERS * ITERS);
    return 0;
}
