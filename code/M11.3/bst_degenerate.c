/* bst_degenerate.c — NAIF / GUVENLIK. Duz bir BST yalnizca anahtarlar dengeli
 * bir sirada geldiginde O(log n)'dir. Ona SIRALI anahtarlar (1,2,3,...) ver ve
 * her dugum bir sag cocuk olur: agac, yuksekligi = N olan bir bagli listeye
 * dejenere olur; boylece arama O(n)'dir - hash collision-DoS (M11.2 Bolum 8) ile
 * ayni algoritmik-karmasiklik saldiri sinifi. Cozum kendini-dengeleyen bir
 * agactir: AYNI sirali anahtarlar AVL'ye konunca yukseklik ~log2(N) kalir.
 * Ikisini de olceriz. M11.3 Bolum 7/Bolum 8/Bolum 9. */
#include <stdio.h>
#include "bst.h"
#include "avl.h"

int main(void)
{
    enum { N = 1000 };

    struct bst b;
    bst_init(&b);
    struct avl a;
    avl_init(&a);

    for (int i = 1; i <= N; i++) {           /* saldirgan: kesin artan */
        bst_insert(&b, i);
        avl_set(&a, i, i);
    }

    printf("inserted %d SORTED keys:\n", N);
    printf("  plain BST height = %d  (degenerate -> O(n) search)\n", bst_height(&b));
    printf("  AVL       height = %d  (balanced   -> O(log n) search)\n", avl_height(&a));

    bst_free(&b);
    avl_free(&a);
    return 0;
}
