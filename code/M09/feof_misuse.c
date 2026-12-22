/* feof_misuse.c - NAIF. Klasik 'while (!feof(f))' bug'i: feof() ancak bir okuma
 * dosya sonunda zaten basarisiz olduktan SONRA true olur, bu yuzden dongu BIR
 * kez fazla doner ve son degeri tekrar isler (burada 30'u iki kez yazar). Dogru
 * kalip, OKUMA cagrisinin kendi donus degerini test eder; o deger tam EOF'ta
 * basarisiz olur. Ikisini de gosteriyoruz. M09 Bolum 7. */
#include <stdio.h>
#include <stdlib.h>

#define FNAME "m09_feof.tmp"

int main(void)
{
    FILE *w = fopen(FNAME, "w");
    if (w == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    fputs("10\n20\n30\n", w);
    fclose(w);

    /* --- NAIF: while(!feof) okuma sonucunu yok sayar --- */
    FILE *f = fopen(FNAME, "r");
    if (f == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    printf("NAIVE while(!feof) :");
    int v = 0;
    while (!feof(f)) {
        (void)fscanf(f, "%d", &v);   /* sonuc yok sayilir -> EOF'ta v bayattir */
        printf(" %d", v);            /* 30'u IKINCI kez yazar */
    }
    putchar('\n');
    fclose(f);

    /* --- DOGRU: okumanin donus degeri uzerinden dongu --- */
    f = fopen(FNAME, "r");
    if (f == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    printf("CORRECT check fscanf:");
    while (fscanf(f, "%d", &v) == 1) {   /* tam EOF'ta biter */
        printf(" %d", v);
    }
    putchar('\n');
    fclose(f);

    remove(FNAME);
    return 0;
}
