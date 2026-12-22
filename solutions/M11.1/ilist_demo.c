/* ilist_demo.c - is basinda intrusive list. 'task' struct'lari STACK uzerinde
 * yasar (liste hicbir sey ayirmaz); container_of her baglantiyi geri kendi
 * task'ina cevirir. Eleman basina bir node malloc eden ve degeri kopyayla
 * saklayan list.c ile karsilastir. M11.1 Bolum 6. */
#include <stdio.h>
#include "ilist.h"

struct task {
    int               id;
    struct ilist_node link;      /* gomulu liste baglantisi (intrusive) */
};

int main(void)
{
    struct ilist_node head;
    ilist_init(&head);

    struct task tasks[3] = { { .id = 10 }, { .id = 20 }, { .id = 30 } };
    for (int i = 0; i < 3; i++) {
        ilist_add_tail(&head, &tasks[i].link);
    }

    struct ilist_node *p;
    printf("tasks:");
    ilist_for_each(p, &head) {
        struct task *t = container_of(p, struct task, link);
        printf(" %d", t->id);
    }
    putchar('\n');

    ilist_del(&tasks[1].link);          /* ortadaki node'un O(1) kaldirilmasi */
    printf("after del task[1]:");
    ilist_for_each(p, &head) {
        struct task *t = container_of(p, struct task, link);
        printf(" %d", t->id);
    }
    putchar('\n');
    return 0;
}
