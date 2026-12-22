/* cache_profile.c - cache davranisi cachegrind ile OLCULUR (tahmin edilmez).
 *
 * Buyuk bir matrisi row-major (adim 1, cache-dostu) vs column-major (adim N,
 * cache-dusmani) gezme. cachegrind cache'i SIMULE eder ve D1/LL miss
 * sayilarini raporlar - somut kanit; M06 Bolum 9'da yalnizca duvar-saati
 * olcumu vardi.
 *
 * Derleme: gcc -O1 -g cache_profile.c -o cache_profile
 * Calistir: valgrind --tool=cachegrind ./cache_profile row
 *           valgrind --tool=cachegrind ./cache_profile col
 * Iki kosum arasindaki "D1  misses" / "D1 miss rate" degerlerini karsilastir.
 * [PLATFORM: Linux; cachegrind = valgrind araci] */

#include <stdio.h>
#include <stdlib.h>

#define N 2048

__attribute__((noinline))
static long sum_row(const int *m)         /* adim 1 - ardisik, cache-dostu */
{
    long s = 0;
    for (size_t i = 0; i < N; i++)
        for (size_t j = 0; j < N; j++)
            s += m[i * N + j];
    return s;
}

__attribute__((noinline))
static long sum_col(const int *m)         /* adim N - her adimda bir satir atlar */
{
    long s = 0;
    for (size_t j = 0; j < N; j++)
        for (size_t i = 0; i < N; i++)
            s += m[i * N + j];
    return s;
}

int main(int argc, char **argv)
{
    int *m = malloc(sizeof *m * N * N);
    if (!m)
        return 1;
    for (size_t k = 0; k < (size_t)N * N; k++)
        m[k] = (int)k;

    long s = (argc > 1 && argv[1][0] == 'c') ? sum_col(m) : sum_row(m);
    printf("mode=%s sum=%ld\n", (argc > 1) ? argv[1] : "row", s);

    free(m);
    return 0;
}
