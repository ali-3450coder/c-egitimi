/* spinlock.c — M14.2 Bolum 6 Sv4: atomic_flag'dan (test-and-set) bir spinlock.
 *
 * atomic_flag, C11'in her uygulamada lock-free oldugunu garanti ettigi TEK
 * tiptir. Bir spinlock, onun uzerine kurulu en basit karsilikli-dislama
 * primitifidir: bayrak temizlENENE kadar onu atomik test-and-set ederek kilitle;
 * temizleyerek kilidi ac. Bir mutex'in (M14.1) aksine, cekismeli bir bekleyen
 * uyumak yerine MESGUL-BEKLER (busy-wait) - yalnizca kritik bolum minik ve bir
 * baglam degisimi (context switch) maliyetinden kisa oldugunda dogru (kernel'ler,
 * per-CPU veri). Bloklayabilecek her sey icin bir mutex kullan.
 *
 *   acquire: while (test_and_set(&f, acquire)) { pause }   // kazanana kadar don
 *   release: clear(&f, release)                            // yazmalari yayinla
 * acquire/release siralamalari bir mutex ile ayni happens-before'u verir; boylece
 * korunan sayac tam ve TSan-temizdir.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread spinlock.c -o spinlock
 * Yarissiz dogrula: gcc -fsanitize=thread -pthread spinlock.c -o sl_tsan
 *                   setarch "$(uname -m)" -R ./sl_tsan
 */
#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>

#define NTHREADS 8
#define PER_THREAD 100000

typedef struct { atomic_flag f; } spinlock;

static void spin_lock(spinlock *s) {
    while (atomic_flag_test_and_set_explicit(&s->f, memory_order_acquire)) {
#if defined(__x86_64__) || defined(__i386__)
        __builtin_ia32_pause();             /* PAUSE: CPU'ya don-dugumuz ipucu */
#endif
    }
}

static void spin_unlock(spinlock *s) {
    atomic_flag_clear_explicit(&s->f, memory_order_release);
}

static spinlock lock = { ATOMIC_FLAG_INIT };
static long counter = 0;                     /* duz long, spinlock ile korunur */

static void *bump(void *arg) {
    (void)arg;
    for (int i = 0; i < PER_THREAD; i++) {
        spin_lock(&lock);
        counter++;                           /* kritik bolum */
        spin_unlock(&lock);
    }
    return NULL;
}

int main(void) {
    pthread_t tids[NTHREADS];
    for (int i = 0; i < NTHREADS; i++) pthread_create(&tids[i], NULL, bump, NULL);
    for (int i = 0; i < NTHREADS; i++) pthread_join(tids[i], NULL);

    long expected = (long)NTHREADS * PER_THREAD;
    printf("spinlock counter = %ld (expected %ld) -> %s\n",
           counter, expected, counter == expected ? "OK: exact, TSan-clean" : "BUG");
    return 0;
}
