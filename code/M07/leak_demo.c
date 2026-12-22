/* leak_demo.c — NAIF. Tahsis eder ve free etmeden doner. Ne crash ne de
 * varsayilan bir runtime abort vardir - sizintilar SESSIZDIR, ki uzun sure
 * calisan sunucularda onlari tehlikeli yapan tam da budur. Valgrind
 * "definitely lost: 40 bytes in 1 blocks" raporlar; ASan'in sizinti
 * dedektoru (LSan) cikista raporlar. Bunu ASLA urune gonderme. M07.1 Bolum 6/Bolum 7. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *a = malloc(10 * sizeof *a);
    if (a == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    for (int i = 0; i < 10; i++) {
        a[i] = i;
    }
    printf("a[9] = %d\n", a[9]);
    /* eksik free(a) -> 40 bayt kesinlikle kayip (definitely lost) */
    return 0;
}
