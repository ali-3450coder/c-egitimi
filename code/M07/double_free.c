/* double_free.c — NAIF / TANIMSIZ DAVRANIS [UB]. Ayni blogu iki kez free
 * eder. glibc basit vakayi tespit eder ve "double free or corruption
 * (fasttop)" ile abort eder; AddressSanitizer "attempting double-free"
 * raporlar. Gercek bir exploit'te double-free, tcache poisoning'in giris
 * noktasidir (M16.2). Bunu ASLA urune gonderme. M07.1 Bolum 7/Bolum 8. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *p = malloc(sizeof *p);
    if (p == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    *p = 42;
    printf("*p = %d\n", *p);

    free(p);          /* ilk free: mesru */
    free(p);          /* [UB] ayni isaretcinin ikinci free'si */

    printf("not reliably reached\n");
    return 0;
}
