/* stack_demo.c - LIFO davranisi ve amortized buyume. M11.1 Bolum 5. */
#include <stdio.h>
#include "stack.h"

int main(void)
{
    struct stack s;
    stack_init(&s);

    for (int i = 1; i <= 5; i++) {
        if (!stack_push(&s, i * 10)) {
            stack_free(&s);
            return 1;
        }
    }
    printf("pushed 5 -> len=%zu cap=%zu\n", stack_len(&s), s.cap);

    int v;
    if (stack_peek(&s, &v)) {
        printf("peek = %d (top, not removed)\n", v);   /* peek: tepe, kaldirilmadi */
    }

    printf("pop order (LIFO):");
    while (stack_pop(&s, &v)) {
        printf(" %d", v);
    }
    putchar('\n');

    stack_free(&s);
    return 0;
}
