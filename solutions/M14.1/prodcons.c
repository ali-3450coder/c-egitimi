/* prodcons.c — M14.1 Bolum 11 MINI-PROJE: sinirli-tampon uretici/tuketici.
 *
 * Ders kitabi eszamanlilik problemi, production seviyesinde. Sabit bir ring
 * buffer (M11.1 kuyrugu) ureticiler ve tuketiciler tarafindan paylasilir. Bir
 * mutex tamponu korur; IKI kosul degiskeni iki bekleme sebebini ifade eder:
 *   - not_full:  tampon doluyken ureticiler burada bekler
 *   - not_empty: tampon bosken tuketiciler burada bekler
 * Her iki yuklem de WHILE dongulerinde yeniden kontrol edilir (spurious/calinmis
 * uyanmalar). Kapanis temizdir: ureticiler toplam N oge koyar, sonra bir `done`
 * bayragi arti bir broadcast, park etmis tuketicileri serbest birakir; boylece
 * her thread cikar ve join olur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread prodcons.c -o prodcons
 * Yarissiz dogrula: gcc -fsanitize=thread -pthread prodcons.c -o pc_tsan
 *                   setarch "$(uname -m)" -R ./pc_tsan
 */
#include <stdio.h>
#include <pthread.h>

#define CAP        8
#define NPROD      3
#define NCONS      3
#define ITEMS_EACH 1000
#define TOTAL      (NPROD * ITEMS_EACH)

typedef struct {
    int buf[CAP];
    int head, tail, count;                /* ring buffer durumu */
    pthread_mutex_t m;
    pthread_cond_t not_full, not_empty;
    int produced, consumed;               /* toplamlar, m ile korunur */
    long checksum;                         /* tuketilen degerlerin toplami, m ile korunur */
} queue;

static void q_init(queue *q) {
    q->head = q->tail = q->count = 0;
    q->produced = q->consumed = 0;
    q->checksum = 0;
    pthread_mutex_init(&q->m, NULL);
    pthread_cond_init(&q->not_full, NULL);
    pthread_cond_init(&q->not_empty, NULL);
}

static void q_destroy(queue *q) {
    pthread_mutex_destroy(&q->m);
    pthread_cond_destroy(&q->not_full);
    pthread_cond_destroy(&q->not_empty);
}

static void *producer(void *raw) {
    queue *q = raw;
    for (int i = 0; i < ITEMS_EACH; i++) {
        pthread_mutex_lock(&q->m);
        while (q->count == CAP) {                  /* tampon dolu: bekle */
            pthread_cond_wait(&q->not_full, &q->m);
        }
        q->buf[q->tail] = 1;                        /* kuyruga koy (deger 1: checksum == TOTAL kolay) */
        q->tail = (q->tail + 1) % CAP;
        q->count++;
        q->produced++;
        pthread_cond_signal(&q->not_empty);         /* bir tuketiciyi uyandir */
        pthread_mutex_unlock(&q->m);
    }
    return NULL;
}

static void *consumer(void *raw) {
    queue *q = raw;
    for (;;) {
        pthread_mutex_lock(&q->m);
        while (q->count == 0 && q->consumed < TOTAL) {  /* bos ama daha gelecek: bekle */
            pthread_cond_wait(&q->not_empty, &q->m);
        }
        if (q->count == 0 && q->consumed >= TOTAL) {     /* bosaldi VE tamamlandi: cik */
            pthread_mutex_unlock(&q->m);
            return NULL;
        }
        int v = q->buf[q->head];                    /* kuyruktan al */
        q->head = (q->head + 1) % CAP;
        q->count--;
        q->consumed++;
        q->checksum += v;
        pthread_cond_signal(&q->not_full);          /* bir ureticiyi uyandir */
        pthread_cond_broadcast(&q->not_empty);       /* tam TOTAL'a vurmus olabiliriz: akranlari birak */
        pthread_mutex_unlock(&q->m);
    }
}

int main(void) {
    queue q;
    q_init(&q);

    pthread_t prod[NPROD], cons[NCONS];
    for (int i = 0; i < NPROD; i++) pthread_create(&prod[i], NULL, producer, &q);
    for (int i = 0; i < NCONS; i++) pthread_create(&cons[i], NULL, consumer, &q);

    for (int i = 0; i < NPROD; i++) pthread_join(prod[i], NULL);

    /* Ureticiler bitti; bos tamponda park etmis tuketicileri uyandir ki
     * consumed >= TOTAL'i gorup cikabilsinler. */
    pthread_mutex_lock(&q.m);
    pthread_cond_broadcast(&q.not_empty);
    pthread_mutex_unlock(&q.m);

    for (int i = 0; i < NCONS; i++) pthread_join(cons[i], NULL);

    printf("produced=%d consumed=%d checksum=%ld (expected %d each)\n",
           q.produced, q.consumed, q.checksum, TOTAL);
    printf("%s\n", (q.produced == TOTAL && q.consumed == TOTAL && q.checksum == TOTAL)
                       ? "OK: nothing lost, nothing duplicated" : "BUG");
    q_destroy(&q);
    return 0;
}
