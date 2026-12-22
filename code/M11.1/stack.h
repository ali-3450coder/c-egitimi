/* stack.h - bir DINAMIK DIZI ile desteklenen LIFO stack (liste degil). Bitisik
 * depolama -> harika cache locality (M06 Bolum 9) ve kapasite ikiye-katlama
 * araciligiyla amortized O(1) push. Pointer-chasing liste ile karsilastir.
 * M11.1 Bolum 3/Bolum 5. */
#ifndef M11_1_STACK_H
#define M11_1_STACK_H

#include <stdbool.h>
#include <stddef.h>

typedef int stack_val;

struct stack {
    stack_val *data;
    size_t     len;
    size_t     cap;
};

void   stack_init(struct stack *s);
bool   stack_push(struct stack *s, stack_val v);    /* amortized O(1); OOM/overflow'da false */
bool   stack_pop(struct stack *s, stack_val *out);  /* bossa false */
bool   stack_peek(const struct stack *s, stack_val *out);
size_t stack_len(const struct stack *s);
void   stack_free(struct stack *s);

#endif /* M11_1_STACK_H */
