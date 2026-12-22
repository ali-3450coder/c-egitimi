/* hello.c - 4 derleme asamasini adim adim gezmek icin kullanilan klasik
 * program: preprocess (.i) -> compile (.s) -> assemble (.o) -> link.
 * M01 Bolum 3/Bolum 5. */
#include <stdio.h>

#define GREETING "Hello, toolchain!"   /* preprocessor tarafindan genisletilir */

int main(void)
{
    puts(GREETING);
    return 0;
}
