/* list_iter_uaf_naive.c - NAIF / TANIMSIZ DAVRANIS [UB]. Klasik
 * iterator-gecersizlestirme hatasi: mevcut node'u free et, sonra dongunun
 * guncellemesi 'n = n->next' yeni free edilmis pointer uzerinden okur ->
 * use-after-free. Cozum, free etmeden ONCE 'next'i kaydetmektir (bkz.
 * list.c'deki list_free). AddressSanitizer heap-use-after-free raporlar.
 * BUNU ASLA yayina alma. M11.1 Bolum 7. */
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

int main(void)
{
    struct list l;
    list_init(&l);
    list_push_back(&l, 1);
    list_push_back(&l, 2);
    list_push_back(&l, 3);

    /* NAIF: free(n) sonra for-guncellemesi free edilmis n'yi dereference eder. */
    for (struct list_node *n = l.head; n != NULL; n = n->next) {
        free(n);                 /* node free edildi... */
        /* ...dongu simdi free edilmis bellek uzerinde n->next'i degerlendirir -> [UB] */
    }

    printf("not reliably reached\n");
    return 0;
}
