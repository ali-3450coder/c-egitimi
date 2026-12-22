/* intrusive_list.c — M08 Bolum 6 Sv4: 'next' isaretcisi dugumun ICINDE yasayan
 * tek yonlu bagli liste (kendine-referansli struct); pool allocator'in serbest
 * listesiyle (M07.2) ve Linux kernel'in list_head'iyle ayni desen. Bu, M08
 * struct'larindan M11 veri yapilarina kopru. M08 Bolum 6. */
#include <stdio.h>
#include <stdlib.h>

struct node {
    int          value;
    struct node *next;     /* kendine-referansli: liste bagi */
};

/* One ekle; yeni head'i, ya da alloc basarisizsa eski head'i doner. */
static struct node *list_push(struct node *head, int value, int *ok)
{
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        *ok = 0;
        return head;
    }
    n->value = value;
    n->next  = head;
    *ok = 1;
    return n;
}

static void list_free(struct node *head)
{
    while (head != NULL) {
        struct node *next = head->next;   /* dugumu free etmeden ONCE bagi sakla */
        free(head);
        head = next;
    }
}

int main(void)
{
    struct node *head = NULL;
    int ok;

    for (int i = 1; i <= 5; i++) {
        head = list_push(head, i * 10, &ok);
        if (!ok) {
            list_free(head);
            return EXIT_FAILURE;
        }
    }

    printf("list:");
    for (struct node *p = head; p != NULL; p = p->next) {
        printf(" %d", p->value);
    }
    putchar('\n');

    list_free(head);
    return 0;
}
