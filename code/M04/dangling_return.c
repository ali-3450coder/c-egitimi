/* dangling_return.c - NAIF / TANIMSIZ DAVRANIS [UB]. Yerel bir degiskenin
 * adresini dondurur. Yerelin omru 'return'de biter, bu yuzden pointer
 * derhal sarkar (dangle). Dereference edilen deger deterministik DEGILDIR
 * - bu dosya YALNIZCA derleyici uyarisini (-Wreturn-local-addr) ve
 * AddressSanitizer'in (stack-use-after-return) bunu yakalayisini gostermek
 * icin var. Bunu ASLA yazma. M04 Bolum 7/Bolum 8. */
#include <stdio.h>

static int *make_dangling(void)
{
    int local = 42;
    return &local;          /* [UB] adres yerelin omrunun disina kacar */
}

int main(void)
{
    int *p = make_dangling();
    printf("deref dangling pointer: %d\n", *p);   /* [UB] olu nesnenin okunmasi */
    return 0;
}
