/* basics.c - adres-alma (&), dereference (*) ve pointer'in aslinda bir
 * adres tutan degerden ibaret oldugu. Pointer uzerinden yazmak orijinal
 * nesneyi degistirir. M05 Bolum 3/Bolum 5. */
#include <stdio.h>

int main(void)
{
    int x = 42;
    int *p = &x;            /* p, x'in ADRESINI tutar */

    printf("x=%d  &x=%p  p=%p  *p=%d\n", x, (void *)&x, (void *)p, *p);

    *p = 100;               /* pointer uzerinden yaz -> x'i degistirir */
    printf("after *p = 100 : x=%d\n", x);
    return 0;
}
