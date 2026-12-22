/* greet.c - kutuphane implementasyonu. M01 Bolum 3'te iki yolla kurulur:
 *   static : ar rcs libgreet.a greet.o     (binary'nin icine kopyalanir)
 *   shared : gcc -shared -fPIC -o libgreet.so greet.o  (calisma aninda yuklenir)
 */
#include <stdio.h>
#include "greet.h"

void greet(const char *name)
{
    printf("Hello, %s!\n", name);
}
