/* skiplist_degenerate.c - NAIF / GUVENLIK. Bir skip list'in O(log n)'i RASTGELE
 * seviyelerden gelir. Seviye ureteci her zaman 1 dondururse (bozuk RNG ya da onu
 * tahmin edip/zorlayabilen bir saldirgan), her dugum yalnizca seviye 0'da kalir -
 * yapi O(n) aramali duz sirali bir bagli listeye cokerek, tipki dejenere bir BST
 * (M11.3) ya da hash collision-DoS (M11.2) gibi. Yalnizca seviye 1'lik bir liste
 * kurar ve bir aramanin ziyaret etmesi gereken dugumleri sayariz. M11.4a Bolum 7/Bolum 8. */
#include <stdio.h>
#include <stdlib.h>

struct node {
    int          key;
    struct node *next;
};

int main(void)
{
    enum { N = 1000 };

    /* yalnizca seviye 1'lik "skip" list == siradan sirali tek yonlu bagli liste */
    struct node *head = NULL;
    struct node **tail = &head;
    for (int i = 1; i <= N; i++) {                 /* sirali ekleme */
        struct node *n = malloc(sizeof *n);
        if (n == NULL) {
            perror("malloc");
            return 1;
        }
        n->key = i;
        n->next = NULL;
        *tail = n;
        tail = &n->next;
    }

    /* en buyuk anahtari ara: her dugumu gezmek zorunda */
    int target = N;
    long visited = 0;
    for (struct node *n = head; n != NULL; n = n->next) {
        visited++;
        if (n->key == target) {
            break;
        }
    }
    printf("degenerate skip list (level 1 only): search(%d) visited %ld nodes -> O(n)\n",
           target, visited);
    printf("a proper random-level skip list would visit ~log2(%d) = ~10 nodes\n", N);

    for (struct node *n = head; n != NULL; ) {
        struct node *nx = n->next;
        free(n);
        n = nx;
    }
    return 0;
}
