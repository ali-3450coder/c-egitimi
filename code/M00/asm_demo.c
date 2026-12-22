/* asm_demo.c — C'nin gercek makine komutlarina indirgendiginin kaniti.
 * M00 Bolum 5. add_scaled() fonksiyonunun -O2 Intel assembly ciktisini
 * gercek derleyiciden (asla ezberden degil) gosteriyoruz. Harici baglanti
 * (external linkage) sembolun -O2'de bile uretilmesini saglar. */
#include <stdio.h>

/* Ilginc kisim 'b * 4': derleyici carpma islemini shift+add'e cevirmekte
 * serbesttir. Ne yaptigini assembly kaniti gostersin. */
int add_scaled(int a, int b)
{
    return a + b * 4;
}

int main(void)
{
    printf("%d\n", add_scaled(10, 5));   /* 10 + 5*4 = 30 */
    return 0;
}
