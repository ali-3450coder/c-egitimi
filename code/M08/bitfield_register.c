/* bitfield_register.c — bitfield'lar birkac kucuk alani tek bir tam sayi
 * birimine paketler; bir durum register'ini ya da bayrak sozcugunu elle
 * shift/mask yapmadan modellemenin klasik yolu. DIKKAT: C standardi birim
 * icindeki bit SIRASINI, alan bindirmesini (straddling) ve depolama birimini
 * IMPLEMENTATION-DEFINED birakir - kompakt bellek-ici bayraklar icin uygun,
 * ama gercek MMIO/wire duzenleri icin acik shift & mask'i (M03) tercih et.
 * M08 Bolum 4/Bolum 7. */
#include <stdio.h>

/* kucuk bir durum register'i: uc tek-bit bayrak + 5-bitlik sayac */
struct status {
    unsigned ready    : 1;
    unsigned error    : 1;
    unsigned overflow : 1;
    unsigned count    : 5;   /* 0..31 tutar */
};

int main(void)
{
    struct status s = { .ready = 1, .overflow = 1, .count = 20 };
    printf("ready=%u error=%u overflow=%u count=%u\n",
           s.ready, s.error, s.overflow, s.count);
    printf("sizeof(struct status)=%zu (8 used bits packed into one unit)\n",
           sizeof(struct status));

    s.error = 1;
    s.count = 31;             /* 5 bitte temsil edilebilir maksimum */
    printf("updated: error=%u count=%u (5-bit max)\n", s.error, s.count);
    return 0;
}
