/* main_lib.c - libgreet'e (static veya shared) baglanir. Static kutuphaneyle
 * kod icine kopyalanir; shared kutuphaneyle 'ldd' libgreet.so'ya
 * calisma-zamani bagimliligi gosterir. M01 Bolum 3/Bolum 5. */
#include "greet.h"

int main(void)
{
    greet("linker");
    return 0;
}
