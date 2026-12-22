/* coverage_demo.c - gcov ile satir/dal (line/branch) coverage.
 *
 * Coverage, "testlerim kodun hangi kismini gercekten calistirdi?" sorusunu
 * yanitlar. --coverage ile derle, calistir, sonra `gcov coverage_demo.c`
 * satir basi calistirma sayilariyla coverage_demo.c.gcov'u yazar; '#####'
 * hic calismamis (test edilmemis) satirlari isaretler. Coverage-guided
 * fuzzer'lar (libFuzzer, Bolum 5.3) girdi uretimini TAM DA bu sinyalle
 * yonlendirir - kapanmamis dallara ulasmak icin.
 *
 * Derleme: gcc -O0 -g --coverage coverage_demo.c -o coverage_demo
 * Calistir: ./coverage_demo ; gcov coverage_demo.c
 * main() bilerek yalnizca BAZI dallari calistirir -> x>100 kolu kapsanmadan kalir.
 * [PLATFORM: gcov gcc ile gelir] */

#include <stdio.h>

static int classify(int x)
{
    if (x < 0)
        return -1;              /* negatif kol - kapsandi */
    if (x == 0)
        return 0;               /* sifir kolu  - kapsandi */
    if (x > 100)
        return 2;               /* buyuk kol   - main() bunu ASLA calistirmaz */
    return 1;                   /* normal kol  - kapsandi */
}

int main(void)
{
    printf("%d\n", classify(-5));   /* negatif */
    printf("%d\n", classify(0));    /* sifir */
    printf("%d\n", classify(50));   /* normal */
    /* classify(200) hic cagrilmaz -> gcov x>100 satirini ##### olarak gosterir */
    return 0;
}
