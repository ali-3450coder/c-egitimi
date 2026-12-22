/* timing_measure.c — M16.5 Bolum 5/Bolum 9: naive vs constant-time karsilastirmanin
 * SURE farkini GERCEKTEN olc. Yan-kanalin somut kaniti.
 *
 * ETIK CERCEVE (Bolum 12): savunma amacli olcum; saldiri araci degil.
 *
 * Uzun bir buffer (64 byte) uzerinde iki senaryoyu tekrar tekrar calistiririz:
 *   - "early": ilk byte'tan farkli  -> naive erken doner (az is)
 *   - "late" : son byte'tan farkli  -> naive sona kadar gider (cok is)
 * naive_equal'da bu ikisi arasinda OLCULEBILIR sure farki cikar (secret-dependent).
 * ct_equal'da fark kaybolur (icerikten bagimsiz). NOT: mutlak sayilar makineye/gurultuye
 * gore oynar; ONEMLI OLAN early vs late ORANI: naive'de belirgin, ct'de ~1.0.
 *
 * Build: gcc -std=c17 -O2 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            timing_measure.c -o timing_measure
 */
#include <stdio.h>
#include <stddef.h>
#include <time.h>

#define N     64
#define ITERS 20000000UL

static int naive_equal(const unsigned char *a, const unsigned char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}

int ct_equal(const unsigned char *a, const unsigned char *b, size_t n) {
    volatile unsigned char diff = 0;
    for (size_t i = 0; i < n; i++) {
        diff = (unsigned char)(diff | (unsigned char)(a[i] ^ b[i]));
    }
    return (diff == 0) ? 1 : 0;
}

/* Derleyici cagriyi tamamen elemesin diye sonucu topla (M17.2 dead-store dersi). */
static double bench(int (*cmp)(const unsigned char *, const unsigned char *, size_t),
                    const unsigned char *sec, const unsigned char *guess) {
    volatile unsigned long sink = 0;
    clock_t t0 = clock();
    for (unsigned long k = 0; k < ITERS; k++) {
        sink = sink + (unsigned long)cmp(sec, guess, N);
    }
    clock_t t1 = clock();
    (void)sink;
    return (double)(t1 - t0) / CLOCKS_PER_SEC;
}

int main(void) {
    unsigned char secret[N];
    unsigned char early[N];
    unsigned char late[N];
    for (int i = 0; i < N; i++) { secret[i] = (unsigned char)(i + 1); early[i] = secret[i]; late[i] = secret[i]; }
    early[0]   = 0xFF;   /* ilk byte farkli */
    late[N - 1] = 0xFF;  /* sadece son byte farkli */

    double n_early = bench(naive_equal, secret, early);
    double n_late  = bench(naive_equal, secret, late);
    double c_early = bench(ct_equal,    secret, early);
    double c_late  = bench(ct_equal,    secret, late);

    printf("naive: early=%.3fs late=%.3fs  oran(late/early)=%.2fx  <- SIZINTI\n",
           n_early, n_late, n_late / n_early);
    printf("ct   : early=%.3fs late=%.3fs  oran(late/early)=%.2fx  <- ~1.0, sizinti yok\n",
           c_early, c_late, c_late / c_early);
    return 0;
}
