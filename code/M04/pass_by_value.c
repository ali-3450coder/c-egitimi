/* pass_by_value.c - C HER SEYI deger ile gecirir: bir fonksiyon
 * argumanlarinin kopyalarini alir. Cagiranin bir degiskenini degistirmek
 * icin onun adresini (bir pointer) gecmek zorundasin - M05'in gerekcesi.
 * M04 Bolum 3/Bolum 5. */
#include <stdio.h>

/* NAIF: a ve b'nin kopyalarini alir; onlari takas etmek yalnizca yerel
 * kopyalari degistirir. Cagiranin degiskenlerine dokunulmaz. */
static void swap_broken(int a, int b)
{
    int t = a;
    a = b;
    b = t;
    (void)a;            /* "set but unused" uyarisini sustur: bug ZATEN bu */
    (void)b;
}

/* Production: ADRESLERI alir; orijinalleri takas etmek icin dereference eder. */
static void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

int main(void)
{
    int x = 1, y = 2;

    swap_broken(x, y);
    printf("after swap_broken: x=%d y=%d  (unchanged — copies swapped)\n", x, y);

    swap(&x, &y);
    printf("after swap:        x=%d y=%d  (swapped — addresses passed)\n", x, y);
    return 0;
}
