/* tsan_demo.c - ThreadSanitizer'in yakaladigi bir data race (M14.1 koprusu).
 *
 * Iki thread paylasilan bir sayaci mutex olmadan artirir. Sonuc sadece yanlis
 * (kayip guncellemeler) degil - undefined behavior'dir. TSan yarisan READ ve
 * WRITE'i her iki thread stack'iyle raporlar; ciplak bir yanlis sayi bunu yapamaz.
 *
 * Build: gcc -g -O1 -fsanitize=thread tsan_demo.c -o tsan_demo -lpthread
 * ENV: WSL2'de `setarch $(uname -m) -R ./tsan_demo` (ASLR kapali) ile calistir,
 * yoksa TSan "unexpected memory mapping" ile abort eder (M14.1'de belgelendi).
 * NAIF: senkronize edilmemis paylasilan-sayac artirimi. */

#include <stdio.h>
#include <pthread.h>

static long counter = 0;              /* paylasilan, senkronize edilmemis -> RACE */

static void *worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < 100000; i++)
        counter++;                    /* kilitsiz read-modify-write */
    return NULL;
}

int main(void)
{
    pthread_t a, b;
    pthread_create(&a, NULL, worker, NULL);
    pthread_create(&b, NULL, worker, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("counter = %ld (expected 200000)\n", counter);
    return 0;
}
