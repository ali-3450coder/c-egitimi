/* aba_demo.c — M14.2 Bolum 7/Bolum 8: ABA problemi, klasik lock-free tuzak.
 *
 * Bir CAS yalnizca degerin DEGISMEDIGINI kontrol eder - hicbir sey olmadigini
 * degil. Bir deger, bir thread'in okumasi ile compare_exchange'i arasinda
 * A -> B -> A giderse, CAS altta dunya degismis olsa bile BASARILI olur. Bir
 * lock-free stack'te bu felakettir: free-edilmis/yeniden-kullanilmis bir dugumun
 * adresi yeniden belirebilir ve CAS neseyle bayat bir `next` isaretcisini
 * baglar, yapiyi bozar.
 *
 * Bu demo ABA'yi somut ve DETERMINISTIK yapar (tek-thread, senaryolanmis ic ice
 * gecme); boylece mekanizma net olur:
 *   T1 top = A okur (ve A->next = X'i hatirlar).
 *   T2 A'yi pop eder, X'i pop eder, A'yi geri push eder: top yine A, ama A->next
 *   artik cop.
 *   T1'in CAS(top, A -> A->next)'i basarir (deger hala A!) ve top'u bayat X'e
 *   koyar - artik stack'te olmayan bir dugum. Bozulma.
 *
 * COZUM: isaretciyi monoton artan bir sayacla etiketle (tek CAS'ta ptr+counter,
 * mesela 128-bit `cmpxchg16b` / `_Atomic` struct), ya da bir okuyucu tutarken
 * adresler yeniden kullanilmasin diye hazard pointer / RCU / epoch reclamation
 * kullan. treiber_stack.c bu uyariya deginir.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            aba_demo.c -o aba_demo
 */
#include <stdio.h>
#include <stdatomic.h>

typedef struct node { int id; struct node *next; } node;

int main(void) {
    /* Uc dugum; stack top -> A -> X -> (NULL). */
    node X = { .id = 'X', .next = NULL };
    node A = { .id = 'A', .next = &X };
    _Atomic(node *) top = &A;

    /* --- T1 bir pop'a baslar: top'u ve amaclanan yeni top'u okur. --- */
    node *t1_seen = atomic_load(&top);          /* t1_seen = &A */
    node *t1_newtop = t1_seen->next;            /* t1_newtop = &X (anlik goruntu!) */
    printf("T1 read top=%c, plans to set top=%c\n", t1_seen->id, t1_newtop->id);

    /* --- T2 aradaki boslukta tumuyle calisir: A'yi pop, X'i pop, A'yi geri push. --- */
    atomic_store(&top, X.next);                  /* A'yi pop -> top = NULL... */
    /* (gercek bir allocator'da X simdi free edilip bellegi yeniden kullanilabilir) */
    A.next = NULL;                               /* A yeniden kullanildi: next'i artik t1'e gore BAYAT */
    atomic_store(&top, &A);                      /* A'yi push -> top = &A yine ("A...A") */
    printf("T2 did A->B->A: top=%c again, but A.next is now NULL (was X)\n", A.id);

    /* --- T1 CAS'ini surdurur: top == &A hala, bu yuzden bayat veriyle BASARIR. --- */
    node *expected = t1_seen;                    /* &A */
    if (atomic_compare_exchange_strong(&top, &expected, t1_newtop)) {
        printf("T1 CAS SUCCEEDED (value still A) -> top set to STALE %c\n", t1_newtop->id);
        printf("ABA BUG: top now points to X, a node no longer in the stack\n");
    } else {
        printf("CAS failed (would need ABA protection to detect this)\n");
    }
    return 0;
}
