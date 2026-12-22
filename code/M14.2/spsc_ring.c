/* spsc_ring.c — M14.2 Bolum 5/Bolum 11 cekirdegi: iki atomik indeks ve
 * acquire-release siralamasindan kurulu LOCK-FREE tek-uretici/tek-tuketici
 * (single-producer/single-consumer) ring buffer.
 *
 * Bu, M14.1'in prodcons.c'sinin (bir mutex + iki condvar kullaniyordu) lock-free
 * evrimidir. Tam olarak BIR uretici ve BIR tuketici ile CAS'a bile gerek yok:
 * uretici `head`e sahiptir, tuketici `tail`e sahiptir ve o indeksler uzerindeki
 * acquire/release slot yazmalarini guvenle yayinlar.
 *   - uretici: slotu yaz, sonra RELEASE-store head (slotu yayinlar)
 *   - tuketici: ACQUIRE-load head; yeni head'i gorurse slot yazmasi gorunurdur.
 *     Okuduktan sonra slotu bosaltmak icin RELEASE-store tail.
 * Dolu'yu bos'tan ayirmak icin bir slot bos birakilir (klasik ring numarasi).
 *
 * Yalnizca SPSC: birden fazla uretici/tuketici ile CAS gerekir (treiber_stack.c).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread spsc_ring.c -o spsc_ring
 * Yarissiz dogrula: gcc -fsanitize=thread -pthread spsc_ring.c -o spsc_tsan
 *                   setarch "$(uname -m)" -R ./spsc_tsan
 */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdatomic.h>
#include <pthread.h>

#define CAP   1024                          /* ikinin kuvveti; kullanilabilir slot = CAP-1 */
#define MASK  (CAP - 1)
#define TOTAL 1000000

static int64_t ring[CAP];
static atomic_size_t head = 0;             /* sonraki yazma indeksi (uretici sahibi) */
static atomic_size_t tail = 0;             /* sonraki okuma indeksi  (tuketici sahibi) */
static _Atomic int g_abort = 0;            /* tuketici baslatilamazsa ureticiyi durdur */

static int try_push(int64_t v) {
    size_t h = atomic_load_explicit(&head, memory_order_relaxed);  /* head'e biz sahibiz */
    size_t next = (h + 1) & MASK;
    if (next == atomic_load_explicit(&tail, memory_order_acquire)) {
        return 0;                           /* dolu */
    }
    ring[h] = v;                            /* head'i yayinlamadan ONCE slotu yaz */
    atomic_store_explicit(&head, next, memory_order_release);
    return 1;
}

static int try_pop(int64_t *out) {
    size_t t = atomic_load_explicit(&tail, memory_order_relaxed);  /* tail'e biz sahibiz */
    if (t == atomic_load_explicit(&head, memory_order_acquire)) {
        return 0;                           /* bos */
    }
    *out = ring[t];                         /* uretici tarafindan yayinlanan slotu oku */
    atomic_store_explicit(&tail, (t + 1) & MASK, memory_order_release);
    return 1;
}

static void *producer(void *arg) {
    (void)arg;
    for (int64_t i = 1; i <= TOTAL; i++) {
        while (!try_push(i)) {
            if (atomic_load_explicit(&g_abort, memory_order_acquire)) {
                return NULL;
            }
        }
    }
    return NULL;
}

static void *consumer(void *arg) {
    int64_t *sum = arg;
    int64_t got = 0, v;
    while (got < TOTAL) {
        if (try_pop(&v)) { *sum += v; got++; }
    }
    return NULL;
}

int main(void) {
    pthread_t pt, ct;
    int64_t sum = 0;
    if (pthread_create(&pt, NULL, producer, NULL) != 0) {
        perror("pthread_create producer");
        return 1;
    }
    if (pthread_create(&ct, NULL, consumer, &sum) != 0) {
        perror("pthread_create consumer");
        atomic_store_explicit(&g_abort, 1, memory_order_release);
        pthread_join(pt, NULL);
        return 1;
    }
    pthread_join(pt, NULL);
    pthread_join(ct, NULL);

    int64_t expected = (int64_t)TOTAL * ((int64_t)TOTAL + 1) / 2; /* 1+2+...+TOTAL */
    printf("spsc_ring: consumed sum = %" PRId64 " (expected %" PRId64 ") -> %s [lock-free, no mutex]\n",
           sum, expected, sum == expected ? "OK" : "BUG");
    return (sum == expected) ? 0 : 1;
}
