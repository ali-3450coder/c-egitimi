/* bst_demo.c — BST temelleri: in-order gezinti SIRALI anahtarlar verir ve uc
 * silme vakasi da calisir. M11.3 Bolum 5. */
#include <stdio.h>
#include "bst.h"

static void print_key(int key, void *ctx)
{
    (void)ctx;
    printf(" %d", key);
}

int main(void)
{
    struct bst t;
    bst_init(&t);

    int keys[] = { 50, 30, 70, 20, 40, 60, 80 };
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; i++) {
        bst_insert(&t, keys[i]);
    }

    printf("inorder (sorted):");
    bst_inorder(&t, print_key, NULL);
    printf("\nlen=%zu height=%d\n", bst_len(&t), bst_height(&t));

    printf("contains 40: %s, contains 99: %s\n",
           bst_contains(&t, 40) ? "yes" : "no",
           bst_contains(&t, 99) ? "yes" : "no");

    bst_delete(&t, 20);                         /* yaprak */
    bst_delete(&t, 30);                         /* iki cocuk -> ardil 40 */
    printf("after delete 20 (leaf), 30 (two children):");
    bst_inorder(&t, print_key, NULL);
    printf("\nlen=%zu\n", bst_len(&t));

    bst_free(&t);
    return 0;
}
