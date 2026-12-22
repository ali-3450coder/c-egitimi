/* opaque_demo.c — opaque counter'i yalnizca API'si uzerinden kullanir. Ic
 * yapisina dokunamaz: burada 'c->value' yazmak DERLEME HATASI olurdu
 * ("dereferencing pointer to incomplete type") - ki tam da istedigimiz
 * kapsulleme garantisi budur. M08 Bolum 5. */
#include <stdio.h>
#include "opaque.h"

int main(void)
{
    counter *c = counter_new(10);
    if (c == NULL) {
        return 1;
    }

    counter_inc(c);
    counter_inc(c);
    printf("counter = %d\n", counter_get(c));

    /* c->value = 99;   <-- DERLENMEZDI: 'counter' burada eksik (incomplete) */

    counter_free(c);
    return 0;
}
