/* false_sharing.c — M14.2 Bolum 9: "bagimsiz" atomikler gizlice carpistiginda.
 *
 * Iki thread iki FARKLI atomik sayaci gunceller - mantiksal olarak paylasim yok.
 * Ama iki sayac da AYNI 64-baytlik cache line'a duserse, bir cekirdegin her
 * yazmasi digerinin o line kopyasini gecersiz kilar (MESI), onu ileri geri
 * sektirir. Bu "false sharing" (yanlis paylasim), sifir mantiksal cekismeyle bir
 * buyukluk mertebesi maliyet cikarabilir. Cozum, her sicak degiskenin kendi
 * line'ina sahip olmasi icin padding/hizalamadir (M08 hizalama koprusu):
 * `_Alignas(64)`.
 *
 * Bu program her iki yerlesimi de zamanlar; boylece maliyet iddia degil GERCEKtir.
 * Kesin oran CPU/zamanlayiciya gore degisir, ama padded acikca daha hizli olmali.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -O2 -pthread false_sharing.c -o false_sharing
 */
#include <stdio.h>
#include <stdatomic.h>
#include <stdalign.h>
#include <pthread.h>
#include <time.h>

#define ITERS 50000000

/* PAYLASILAN yerlesim: iki sayac bitisik -> ayni cache line. */
static struct { _Atomic long a; _Atomic long b; } shared;

/* PADDED yerlesim: her sayac kendi 64-baytlik cache line'ina zorlanir. */
static struct {
    alignas(64) _Atomic long a;
    alignas(64) _Atomic long b;
} padded;

static void *hammer(void *p) {
    _Atomic long *c = p;
    for (long i = 0; i < ITERS; i++)
        atomic_fetch_add_explicit(c, 1, memory_order_relaxed);
    return NULL;
}

static double run(_Atomic long *x, _Atomic long *y) {
    struct timespec t0, t1;
    pthread_t ta, tb;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    pthread_create(&ta, NULL, hammer, x);
    pthread_create(&tb, NULL, hammer, y);
    pthread_join(ta, NULL);
    pthread_join(tb, NULL);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    return (double)(t1.tv_sec - t0.tv_sec) + (double)(t1.tv_nsec - t0.tv_nsec) / 1e9;
}

int main(void) {
    double f = run(&shared.a, &shared.b);     /* false sharing */
    double p = run(&padded.a, &padded.b);     /* cache-line izole */
    printf("false-shared : %.3f s\n", f);
    printf("padded (64B) : %.3f s\n", p);
    printf("speedup from padding: %.2fx\n", f / p);
    return 0;
}
