/* vec_demo.c - makro sablonunu 'int' icin ornekle ve tipli vektoru kullan.
 * Yanlis tipte bir deger push etmek bir DERLEME hatasidir (gercek tip
 * guvenligi), her seyi kabul edecek void*-tabanli bir container'in aksine.
 * M10 Bolum 6. */
#include <stdio.h>
#include "vec.h"

DEFINE_VEC(int)        /* uretir: vec_int, vec_int_push, vec_int_free */

int main(void)
{
    vec_int v = {0};
    for (int i = 0; i < 5; i++) {
        if (vec_int_push(&v, i * i) != 0) {
            vec_int_free(&v);
            return 1;
        }
    }

    printf("vec_int: len=%zu cap=%zu ->", v.len, v.cap);
    for (size_t i = 0; i < v.len; i++) {
        printf(" %d", v.data[i]);
    }
    putchar('\n');

    vec_int_free(&v);
    return 0;
}
