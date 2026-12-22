/* heisenbug.c - gozlemci etkisi: gorunurlugu build'e bagli bir bug.
 *
 * compute() bir yolda ilklenmemis bir yerel degiskeni okur. -O0'da stack slot'u
 * cogu zaman (kazara) 0'dir, bu yuzden bug gizlenebilir; -O2'de derleyici
 * register'i yeniden kullanir, dolayisiyla `acc` coptur ve sonuc degisir. -O2'de
 * gdb altinda `print acc` `<optimized out>` gosterir - debugger'in kendisi bile goremez.
 *
 * GERCEK cozum ilklenmemis bir degeri asla okumamaktir (acc = 0 ile ilkle).
 * Bu dosya "debug'da calisir, release'de bozulur" durumunun NEDEN olustugunu gostermek icin var.
 *
 * Ikisini de build et: gcc -g -O0 heisenbug.c -o heisenbug_O0
 *             gcc -g -O2 heisenbug.c -o heisenbug_O2   (-Wmaybe-uninitialized verir)
 * NAIF: ilklenmemis bir yerel degiskeni okur (UB). RUNTIME dersini zorlamak icin
 * -Wno-maybe-uninitialized ile derlenir (derleyici zaten uyarir - o uyari en ucuz
 * yakalamadir). */

#include <stdio.h>

__attribute__((noinline))
static int compute(int seed)
{
    int acc;                          /* BUG: ilklenmemis */
    if (seed > 0)
        acc = seed * 2;               /* yalnizca seed>0 yolunda atanir */
    return acc + 1;                   /* seed <= 0 iken acc coptur */
}

int main(int argc, char **argv)
{
    (void)argv;
    printf("compute(0)    = %d\n", compute(0));      /* acc'yi ilklenmemis birakir */
    printf("compute(argc) = %d\n", compute(argc));   /* argc >= 1 -> tanimli yol */
    return 0;
}
