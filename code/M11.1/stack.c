/* stack.c - dinamik-dizi stack. Buyume, kapasiteyi bir temp pointer
 * araciligiyla ikiye katlar (amortized O(1); basarisizlikta leak yok, M07.1)
 * ve boyut carpimini overflow'a karsi korur (M02/M07). M11.1 Bolum 5. */
#include "stack.h"
#include <stdlib.h>
#include <stdint.h>

void stack_init(struct stack *s)
{
    s->data = NULL;
    s->len  = 0;
    s->cap  = 0;
}

bool stack_push(struct stack *s, stack_val v)
{
    if (s->len == s->cap) {
        size_t nc = (s->cap != 0) ? s->cap * 2 : 4;
        if (nc > SIZE_MAX / sizeof *s->data) {      /* overflow korumasi */
            return false;
        }
        stack_val *tmp = realloc(s->data, nc * sizeof *s->data);
        if (tmp == NULL) {
            return false;
        }
        s->data = tmp;
        s->cap  = nc;
    }
    s->data[s->len++] = v;
    return true;
}

bool stack_pop(struct stack *s, stack_val *out)
{
    if (s->len == 0) {
        return false;
    }
    *out = s->data[--s->len];
    return true;
}

bool stack_peek(const struct stack *s, stack_val *out)
{
    if (s->len == 0) {
        return false;
    }
    *out = s->data[s->len - 1];
    return true;
}

size_t stack_len(const struct stack *s)
{
    return s->len;
}

void stack_free(struct stack *s)
{
    free(s->data);
    s->data = NULL;
    s->len  = 0;
    s->cap  = 0;
}
