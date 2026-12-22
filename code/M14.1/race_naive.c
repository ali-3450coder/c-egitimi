/* race_naive.c - M14.1 Bolum 5 NAIF / Bolum 8: kanonik DATA RACE.
 *
 * KASITLI NAIF. Bircok thread hicbir senkronizasyon olmadan `counter++` calistirir.
 * `counter++` atomik DEGILDIR - load / add / store'dur (bkz. asm_probe.c). Iki
 * thread ayni degeri load edip ikisi de 1 ekleyip ikisi de store edebilir: bir
 * artis kaybolur. Bu yuzden nihai toplam beklenenden < olur ve calistirmadan
 * calistirmaya degisir.
 *
 * Bu, C11 bellek modeli altinda TANIMSIZ DAVRANIStir (farkli thread'lerden ayni
 * nesneye, en az biri yazma olan, happens-before olmayan iki sirasiz erisim).
 * "Ic ice gecmeyi" (interleaving) tanimliymis gibi dusunme - derleyicinin
 * race'lerin asla olmadigini varsaymasina izin verilir.
 *
 * Tespit et: gcc -fsanitize=thread -pthread race_naive.c -o race_naive
 *            setarch "$(uname -m)" -R ./race_naive   # WSL2'de TSan icin ASLR kapali
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread race_naive.c -o race_naive
 */
#include <stdio.h>
#include <pthread.h>

#define NTHREADS 8
#define PER_THREAD 100000

static long counter = 0;                  /* paylasilan, korumasiz - bug */

static void *bump(void *arg) {
    (void)arg;
    for (int i = 0; i < PER_THREAD; i++) {
        counter++;                        /* RACE: atomik olmayan read-modify-write */
    }
    return NULL;
}

int main(void) {
    pthread_t tids[NTHREADS];
    for (int i = 0; i < NTHREADS; i++) {
        pthread_create(&tids[i], NULL, bump, NULL);
    }
    for (int i = 0; i < NTHREADS; i++) {
        pthread_join(tids[i], NULL);
    }

    long expected = (long)NTHREADS * PER_THREAD;
    printf("expected = %ld\n", expected);
    printf("actual   = %ld\n", counter);
    printf("lost     = %ld  (lost updates from the race)\n", expected - counter);
    return 0;
}
