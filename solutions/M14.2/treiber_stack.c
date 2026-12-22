/* treiber_stack.c — M14.2 Bolum 11 MINI-PROJE: lock-free bir stack (Treiber, 1986).
 *
 * Kanonik lock-free yapi; head isaretcisi uzerinde tek bir CAS dongusunden
 * kurulu. push: top'u oku, new->next'i ona yonelt, top'u eski'den yeni'ye CAS
 * et, basarisizlikta yeniden dene. pop: top'u oku, top'u eski'den old->next'e
 * CAS et, yeniden dene. Birden fazla uretici VE tuketici, mutex yok.
 *
 * ABA UYARISI (aba_demo.c'ye bak): pop edilen dugumleri FREE eden gercek bir
 * lock-free pop, ABA'ya karsi savunmasizdir - yeniden kullanilan bir adres bayat
 * bir CAS'in basarmasini saglar. Production kod etiketli isaretciler / hazard
 * pointer / epoch reclamation gerektirir. BU demoyu bir reclamation semasi
 * olmadan dogru ve dogrulanabilir tutmak icin, dugumler bir kez onceden tahsis
 * edilir ve eszamanli islem sirasinda asla free edilmez (yani adresler ucus
 * ortasinda geri donusturulmez); bunun yerine checksum ile dogrulariz. Bu, CAS
 * mekaniginin durust, sinirli bir gosterimidir - yerine-tak bir allocator degil.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread treiber_stack.c -o treiber_stack
 * Yarissiz dogrula: gcc -fsanitize=thread -pthread treiber_stack.c -o tr_tsan
 *                   setarch "$(uname -m)" -R ./tr_tsan
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdatomic.h>
#include <pthread.h>
#include <sched.h>

#define NPROD   4
#define NCONS   4
#define PER     10000
#define TOTAL   (NPROD * PER)

typedef struct node { int64_t val; _Atomic(struct node *) next; } node;

static _Atomic(node *) top = NULL;
static _Atomic int64_t consumed_count = 0;
static _Atomic int64_t consumed_sum = 0;
static _Atomic int g_abort = 0;

static void push(node *n) {
    node *old = atomic_load_explicit(&top, memory_order_relaxed);
    do {
        atomic_store_explicit(&n->next, old, memory_order_relaxed);
        /* CAS top: old -> n; basarisizlikta `old` tazelenir, yeniden dene */
    } while (!atomic_compare_exchange_weak_explicit(
                 &top, &old, n, memory_order_release, memory_order_relaxed));
}

/* Bir dugum, ya da bossa NULL doner. (Dugumler burada free edilmez - ABA notu.) */
static node *pop(void) {
    node *old = atomic_load_explicit(&top, memory_order_acquire);
    while (old != NULL) {
        node *next = atomic_load_explicit(&old->next, memory_order_relaxed);
        if (atomic_compare_exchange_weak_explicit(
                &top, &old, next, memory_order_acquire, memory_order_acquire)) {
            return old;                      /* kazandi: `old` koparildi */
        }
        /* degilse old CAS tarafindan tazelendi; dongu */
    }
    return NULL;
}

static node *g_pool;                          /* onceden tahsisli; calisma ortasinda free edilmez */

static void *producer(void *raw) {
    int64_t base = *(int64_t *)raw;
    for (int64_t i = 0; i < PER; i++) {
        node *n = &g_pool[base + i];
        n->val = base + i + 1;                /* tum ureticiler boyunca 1..TOTAL degerleri */
        push(n);
    }
    return NULL;
}

static void *consumer(void *arg) {
    (void)arg;
    while (atomic_load_explicit(&consumed_count, memory_order_relaxed) < TOTAL &&
           !atomic_load_explicit(&g_abort, memory_order_acquire)) {
        node *n = pop();
        if (n != NULL) {
            atomic_fetch_add_explicit(&consumed_sum, n->val, memory_order_relaxed);
            atomic_fetch_add_explicit(&consumed_count, 1, memory_order_relaxed);
        } else {
            sched_yield(); /* yigin bosken %100 CPU donusunden kacin */
        }
    }
    return NULL;
}

int main(void) {
    g_pool = malloc(sizeof *g_pool * TOTAL);
    if (g_pool == NULL) return 1;

    pthread_t prod[NPROD], cons[NCONS];
    int64_t bases[NPROD];
    int prod_started = 0, cons_started = 0;
    int rc = 0;

    for (int i = 0; i < NPROD; i++) {
        bases[i] = (int64_t)i * PER;
        if (pthread_create(&prod[i], NULL, producer, &bases[i]) != 0) {
            perror("pthread_create producer");
            atomic_store_explicit(&g_abort, 1, memory_order_release);
            rc = 1;
            break;
        }
        prod_started++;
    }
    if (rc == 0) {
        for (int i = 0; i < NCONS; i++) {
            if (pthread_create(&cons[i], NULL, consumer, NULL) != 0) {
                perror("pthread_create consumer");
                atomic_store_explicit(&g_abort, 1, memory_order_release);
                rc = 1;
                break;
            }
            cons_started++;
        }
    }

    for (int i = 0; i < prod_started; i++) pthread_join(prod[i], NULL);
    for (int i = 0; i < cons_started; i++) pthread_join(cons[i], NULL);

    if (rc == 0) {
        int64_t expected_sum = (int64_t)TOTAL * ((int64_t)TOTAL + 1) / 2;
        int64_t got_sum = atomic_load(&consumed_sum);
        int64_t got_cnt = atomic_load(&consumed_count);
        printf("treiber: pushed=%d popped=%" PRId64 " sum=%" PRId64 " (expected %" PRId64 ") -> %s\n",
               TOTAL, got_cnt, got_sum, expected_sum,
               (got_cnt == TOTAL && got_sum == expected_sum) ? "OK: lock-free, nothing lost" : "BUG");
    }
    free(g_pool);
    return rc;
}
