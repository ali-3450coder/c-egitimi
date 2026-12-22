/* demo.c — entegrasyon yuruyusu: is basina dogru allocator'i sec.
 *   - arena : birlikte geri alinan gecici, faz-kapsamli tahsisler (mark/rewind)
 *   - pool  : cok sayida sabit-boyutlu liste dugumu, tek tek geri donusturulur
 *   - guard : saldirgan-kontrollu girdiden sag cikmasi gereken genel bir tampon
 * Bu, `all`/`make ci` entegrasyon hedefidir: ASan/UBSan/valgrind altinda temiz
 * calisir. M19.1 Bolum 11. */
#include "arena.h"
#include "pool.h"
#include "guard.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Pool-tahsisli tek yonlu bagli liste dugumu. */
struct node {
    struct node *next;
    int          value;
};

static void demo_arena_scoped(void)
{
    unsigned char backing[1024];
    struct arena a;
    arena_init(&a, backing, sizeof backing);

    /* Tum gecis boyunca kalici tahsis. */
    char *header = arena_alloc(&a, 16, 1);
    memcpy(header, "PARSE-PASS", 11);

    /* Bir faz icin gecici scratch: mark, kullan, rewind. */
    arena_marker scratch = arena_mark(&a);
    for (int i = 0; i < 10; i++) {
        int *tmp = arena_alloc(&a, sizeof(int), sizeof(int));
        if (tmp) { *tmp = i * i; }
    }
    size_t peak = arena_used(&a);
    arena_rewind(&a, scratch);            /* tum scratch'i O(1)'de dusur */

    printf("[arena] header=\"%s\"  peak=%zu  after-rewind=%zu\n",
           header, peak, arena_used(&a));
}

static void demo_pool_nodes(void)
{
    unsigned char backing[8 * sizeof(struct node)];
    struct pool p;
    pool_init(&p, backing, sizeof(struct node), 8);

    struct node *head = NULL;
    for (int i = 0; i < 5; i++) {
        struct node *n = pool_alloc(&p);
        if (!n) { break; }
        n->value = i;
        n->next  = head;
        head     = n;
    }

    int sum = 0;
    for (struct node *n = head; n != NULL; n = n->next) {
        sum += n->value;
    }
    /* Her dugumu pool'a geri donustur (dogrulanmis free'ler). */
    while (head != NULL) {
        struct node *next = head->next;
        pool_free(&p, head);
        head = next;
    }
    printf("[pool ] 5 nodes, sum=%d, back-in-pool=%zu/%zu\n",
           sum, pool_available(&p), (size_t)8);
}

static void demo_guard_buffer(void)
{
    char *buf = guard_alloc(32);
    if (!buf) { perror("guard_alloc"); return; }
    /* Sinirli kopya 32 kullanilabilir bayt icinde kalir: free'de guard'lar saglam. */
    snprintf(buf, 32, "user-input=%d", 42);
    printf("[guard] buffer=\"%s\"  ", buf);
    guard_free(buf);                      /* canary'leri dogrular, zehirler, free eder */
    printf("freed clean\n");
}

int main(void)
{
    demo_arena_scoped();
    demo_pool_nodes();
    demo_guard_buffer();
    printf("integration demo: OK\n");
    return 0;
}
