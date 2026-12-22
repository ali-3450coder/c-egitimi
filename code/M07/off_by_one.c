/* off_by_one.c — NAIF / TANIMSIZ DAVRANIS [UB]. n bayt icin yer tahsis eder
 * ama n indeksine yazar (klasik "NUL'u unutmak" off-by-one). Gercek bir
 * heap'te tek bir sinir-disi bayt, sonraki chunk'in metadata'sina duser -
 * tarihsel olarak guvenilir bir bozma primitifidir (heap overflow, CWE-787).
 * AddressSanitizer "heap-buffer-overflow" raporlar. Bunu ASLA urune gonderme.
 * M07.1 Bolum 7/Bolum 8. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    size_t n = 8;
    char *s = malloc(n);             /* 8 karakterlik yer, 8 + bir NUL DEGIL */
    if (s == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    memset(s, 'A', n);               /* 8 gecerli baytin tumunu doldur */
    s[n] = '\0';                     /* [UB] indeks 8, 9. bayttir */

    printf("%s\n", s);
    free(s);
    return 0;
}
