/* list_demo.c - doubly-linked list'i bir deque olarak calistir: her iki ucta
 * push, her iki ucta pop, degere gore remove. M11.1 Bolum 5. */
#include <stdio.h>
#include "list.h"

static void print_list(const struct list *l)
{
    printf("[len=%zu]", list_len(l));
    for (const struct list_node *n = l->head; n != NULL; n = n->next) {
        printf(" %d", n->value);
    }
    putchar('\n');
}

int main(void)
{
    struct list l;
    list_init(&l);

    list_push_back(&l, 2);
    list_push_back(&l, 3);
    list_push_front(&l, 1);          /* 1 2 3 */
    printf("after pushes:   ");
    print_list(&l);

    int v;
    list_pop_front(&l, &v);
    printf("pop_front = %d\n", v);   /* 1 */
    list_pop_back(&l, &v);
    printf("pop_back  = %d\n", v);   /* 3 */

    list_push_back(&l, 4);
    list_push_back(&l, 5);           /* 2 4 5 */
    list_remove(&l, 4);              /* 2 5 */
    printf("after remove(4):");
    print_list(&l);

    list_free(&l);
    return 0;
}
