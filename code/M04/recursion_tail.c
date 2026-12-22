/* recursion_tail.c - siradan recursion ile tail recursion, ve optimize
 * edicinin her biriyle ne yaptigi.
 *
 * Iki kasitli secim assembly'yi durust kilar (M04 Bolum 5):
 *   - HARICI linkage ('static' yok): derleyici -O2'de bile her iki
 *     fonksiyonu gercek sembol olarak uretmek zorunda.
 *   - CALISMA-ZAMANI argumani (argc'den turetilmis): derleyici cevabi
 *     derleme-zamaninda sabit-katlayamaz (constant-fold), boylece recursion
 *     uretilen kodda hayatta kalir ve inceleyebiliriz.
 *
 * fact()'te carpma, recursive cagri dondukten SONRA olur, bu yuzden tail
 * cagri degildir. fact_tail()'de recursive cagri SON eylemdir ve bir
 * accumulator sonucu tasir - gcc -O2'de bunu KENDINE-cagrisiz bir donguye
 * cevirir (tail-call optimizasyonu). M04 Bolum 3/Bolum 5/Bolum 9. */
#include <stdio.h>

unsigned long fact(unsigned n)
{
    if (n <= 1) {
        return 1;
    }
    return n * fact(n - 1);            /* tail degil: cagridan sonra is bekliyor */
}

unsigned long fact_tail(unsigned n, unsigned long acc)
{
    if (n <= 1) {
        return acc;
    }
    return fact_tail(n - 1, n * acc);  /* tail: cagridan sonra bekleyen is yok */
}

int main(int argc, char **argv)
{
    /* n derleme-zamaninda bilinmez (argc >= 1, yani argumansizsa n == 5). */
    unsigned n = (unsigned)(argc + 4);
    (void)argv;
    printf("fact(%u) = %lu   fact_tail(%u,1) = %lu\n",
           n, fact(n), n, fact_tail(n, 1));
    return 0;
}
