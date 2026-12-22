/* threadpool.c — M14.1 Bolum 6 Sv4: gorev kuyruklu sabit-boyutlu THREAD POOL.
 *
 * Gorev basi bir thread yaratmak olceklenmez: yaratma/yikma maliyeti ve sinirsiz
 * paralellik. Bir havuz W isci thread'i bir kez yaratir; bunlar paylasilan bir
 * kuyruktan gorevleri (fonksiyon isaretcisi + arg) ceker. Bu, her sunucu
 * isci modelinin yapisal belkemigidir (ve M15'in baglanti islemesine kopru).
 *
 * Senkronizasyon prodcons.c'yi yansitir: bir mutex, bos isciler icin bir
 * not_empty condvar, ve yikimda broadcast edilen bir `shutdown` bayragi; boylece
 * her isci kuyrugu bosaltir sonra temizce cikar ve join olur - gorev dusmez,
 * thread sizmaz.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread threadpool.c -o threadpool
 * Yarissiz dogrula: gcc -fsanitize=thread -pthread threadpool.c -o tp_tsan
 *                   setarch "$(uname -m)" -R ./tp_tsan
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>

#define NWORKERS 4
#define QCAP     128
#define NTASKS   40

typedef struct {
    void (*fn)(void *);
    void *arg;
} task;

typedef struct {
    task q[QCAP];
    int head, tail, count;
    int shutdown;                          /* bir kez set edilir; isciler bosaltir sonra cikar */
    int started;
    pthread_mutex_t m;
    pthread_cond_t not_empty;
    pthread_t workers[NWORKERS];
} pool;

static void *worker_loop(void *raw) {
    pool *p = raw;
    for (;;) {
        pthread_mutex_lock(&p->m);
        while (p->count == 0 && !p->shutdown) {     /* bos: is ya da shutdown bekle */
            pthread_cond_wait(&p->not_empty, &p->m);
        }
        if (p->count == 0 && p->shutdown) {          /* is kalmadi ve kapaniyor: cik */
            pthread_mutex_unlock(&p->m);
            return NULL;
        }
        task t = p->q[p->head];                      /* kilit altinda kuyruktan al */
        p->head = (p->head + 1) % QCAP;
        p->count--;
        pthread_mutex_unlock(&p->m);                  /* gorevi kilit DISINDA calistir */
        t.fn(t.arg);
    }
}

static void pool_destroy(pool *p);

static int pool_init(pool *p) {
    p->head = p->tail = p->count = p->shutdown = p->started = 0;
    if (pthread_mutex_init(&p->m, NULL) != 0) {
        return -1;
    }
    if (pthread_cond_init(&p->not_empty, NULL) != 0) {
        pthread_mutex_destroy(&p->m);
        return -1;
    }
    for (int i = 0; i < NWORKERS; i++) {
        if (pthread_create(&p->workers[i], NULL, worker_loop, p) != 0) {
            perror("pthread_create");
            pool_destroy(p);
            return -1;
        }
        p->started++;
    }
    return 0;
}

/* Basaride 0, kuyruk anlik doluysa -1 doner (cagiran yeniden deneyebilir). */
static int pool_submit(pool *p, void (*fn)(void *), void *arg) {
    pthread_mutex_lock(&p->m);
    if (p->count == QCAP) { pthread_mutex_unlock(&p->m); return -1; }
    p->q[p->tail].fn = fn;
    p->q[p->tail].arg = arg;
    p->tail = (p->tail + 1) % QCAP;
    p->count++;
    pthread_cond_signal(&p->not_empty);              /* bir bos isciyi uyandir */
    pthread_mutex_unlock(&p->m);
    return 0;
}

static void pool_destroy(pool *p) {
    pthread_mutex_lock(&p->m);
    p->shutdown = 1;
    pthread_cond_broadcast(&p->not_empty);           /* cikmalari icin TUM iscileri uyandir */
    pthread_mutex_unlock(&p->m);
    for (int i = 0; i < p->started; i++)
        pthread_join(p->workers[i], NULL);
    pthread_mutex_destroy(&p->m);
    pthread_cond_destroy(&p->not_empty);
}

/* Demo gorevi: argumanini paylasilan bir biriktiriciye atomik olarak ekle. */
static long g_sum = 0;
static pthread_mutex_t g_sum_lock = PTHREAD_MUTEX_INITIALIZER;

static void add_task(void *raw) {
    long v = *(long *)raw;
    pthread_mutex_lock(&g_sum_lock);
    g_sum += v;
    pthread_mutex_unlock(&g_sum_lock);
}

int main(void) {
    pool p;
    if (pool_init(&p) != 0) return 1;

    long *args = malloc(sizeof *args * NTASKS);
    if (args == NULL) {
        pool_destroy(&p);
        return 1;
    }
    long expected = 0;
    for (int i = 0; i < NTASKS; i++) {
        args[i] = i + 1;
        expected += args[i];
        while (pool_submit(&p, add_task, &args[i]) != 0) {
            sched_yield(); /* kuyruk doluyken mesgul beklemeyi azalt */
        }
    }

    pool_destroy(&p);                                /* kuyrugu bosaltir, iscileri join eder */
    printf("threadpool: %d tasks over %d workers, sum=%ld (expected %ld) -> %s\n",
           NTASKS, NWORKERS, g_sum, expected, g_sum == expected ? "OK" : "BUG");
    free(args);
    return 0;
}
