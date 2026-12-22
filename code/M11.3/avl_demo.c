/* avl_demo.c — AVL'nin butun amaci: anahtarlari SIRALI sirada ekle (duz bir
 * BST icin en kotu durum) ve agac DENGELI KALIR - yukseklik n'e dejenere olmak
 * yerine ~log2(n) kalir. In-order siralidir; aralik sorgusu bir dilim doner.
 * M11.3 Bolum 5. */
#include <stdio.h>
#include "avl.h"

static void print_kv(int key, int value, void *ctx)
{
    (void)ctx;
    printf(" %d=%d", key, value);
}
static void print_k(int key, int value, void *ctx)
{
    (void)value;
    (void)ctx;
    printf(" %d", key);
}

int main(void)
{
    struct avl t;
    avl_init(&t);

    for (int i = 1; i <= 7; i++) {            /* SIRALI eklemeler */
        avl_set(&t, i, i * 10);
    }
    printf("after sorted insert 1..7: height=%d (balanced; a BST would be 7)\n",
           avl_height(&t));

    printf("inorder:");
    avl_inorder(&t, print_kv, NULL);
    putchar('\n');

    int v;
    if (avl_get(&t, 4, &v)) {
        printf("get 4 -> %d\n", v);
    }

    printf("range [3,5]:");
    avl_range(&t, 3, 5, print_k, NULL);
    putchar('\n');

    avl_delete(&t, 4);
    printf("after delete 4: height=%d, inorder:", avl_height(&t));
    avl_inorder(&t, print_k, NULL);
    printf(" (len=%zu)\n", avl_len(&t));

    avl_free(&t);
    return 0;
}
