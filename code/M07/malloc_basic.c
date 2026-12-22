/* malloc_basic.c — dort heap primitifi DOGRU kullanildiginda: her tahsis
 * (allocation) kontrol edilir, her blok tam olarak bir kez free edilir, ve
 * realloc bir GECICI (temp) isaretci uzerinden gider; boylece bir hata asla
 * orijinal blogu sizdirmaz. Bu, M07'nin geri kalaninin uzerine kuruldugu
 * temel sozlesmedir. M07.1 Bolum 5. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    /* malloc, BELIRSIZ (indeterminate) icerikli 'size' bayt doner, ya da NULL.
     * 'sizeof *a' ('sizeof(int)' degil) ileride bir tip degisimini atlatir. */
    int *a = malloc(4 * sizeof *a);
    if (a == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    for (int i = 0; i < 4; i++) {
        a[i] = i * i;
    }

    /* GECICI isaretci ile realloc: hata halinde NULL doner ama 'a' gecerli
     * kalir ve yine de free edilmelidir. Dogrudan 'a'ya atamak eski bloga
     * tek erisimi ezerdi -> hata halinde sizinti (leak). */
    int *tmp = realloc(a, 8 * sizeof *a);
    if (tmp == NULL) {
        perror("realloc");
        free(a);
        return EXIT_FAILURE;
    }
    a = tmp;
    for (int i = 4; i < 8; i++) {
        a[i] = i * i;
    }

    printf("a =");
    for (int i = 0; i < 8; i++) {
        printf(" %d", a[i]);
    }
    putchar('\n');

    free(a);          /* tam bir kez; 'a' bundan sonra kullanilmamali */
    return 0;
}
