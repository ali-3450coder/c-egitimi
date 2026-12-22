/* thread_basic.c - M14.1 Bolum 5: indirgenemez thread yasam dongusu.
 *
 * pthread_create bir fonksiyonu, olusturucusuyla AYNI adres uzayini (global'ler,
 * heap, fd'ler) paylasan YENI bir thread'de baslatir - onu kopyalayan fork()'un
 * (M13.1) aksine. pthread_join hedef bitene kadar bloklar ve onun void* donus
 * degerini toplar. Loop indeksini adresle gecmek klasik hatadir, bu yuzden her
 * isci onun yerine KENDI argument nesnesini alir (bkz. Bolum 7).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread thread_basic.c -o thread_basic
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NTHREADS 4

/* Her isci kendi arg'ini alir (paylasilan loop degiskeni yok) ve join eden
 * tarafin sahipligini devraldigi heap'te ayrilmis bir sonuc dondurur. */
typedef struct {
    int id;
    long input;
} worker_arg;

static void *worker(void *raw) {
    const worker_arg *a = raw;           /* paylasilan adres uzayi: arg'i dogrudan okuruz */
    long *result = malloc(sizeof *result);
    if (result == NULL) return NULL;     /* join eden NULL'i basarisizlik olarak ele almali */
    *result = a->input * a->input;       /* onemsiz is: girdinin karesi */
    printf("  worker %d: %ld^2 = %ld\n", a->id, a->input, *result);
    return result;                        /* sahiplik bizi join eden her kime ise gecer */
}

int main(void) {
    pthread_t tids[NTHREADS];
    worker_arg args[NTHREADS];

    for (int i = 0; i < NTHREADS; i++) {
        args[i].id = i;
        args[i].input = i + 1;
        int rc = pthread_create(&tids[i], NULL, worker, &args[i]);
        if (rc != 0) {                    /* pthread_* -1 degil, errno tarzi kodlar dondurur */
            fprintf(stderr, "pthread_create: %d\n", rc);
            return 1;
        }
    }

    long total = 0;
    for (int i = 0; i < NTHREADS; i++) {
        void *ret = NULL;
        pthread_join(tids[i], &ret);      /* thread i cikana kadar bloklar */
        if (ret != NULL) {
            total += *(long *)ret;
            free(ret);                    /* isci'nin heap sonucunun sahibi artik biziz */
        }
    }
    printf("main: joined all, sum of squares = %ld\n", total);
    return 0;
}
