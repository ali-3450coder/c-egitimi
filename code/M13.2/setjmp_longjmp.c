/* setjmp_longjmp.c - YERELDISI bir sicrama: longjmp() stack'i tum ara donus
 * yollarini atlayarak dogrudan bir setjmp() noktasina geri sarar. Bu, C'nin
 * "throw/catch"idir - derin hata kurtarmasi icin kullanilir. setjmp() ilk seferde
 * 0 doner (baglami kaydeder) ve ona sicrandiginda longjmp() degerini doner. Atlanan
 * frame'lerin temizligi CALISTIRILMAZ, tam da tehlike budur (Bolum 7/Bolum 8). M13.2. */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf env;

static void deep3(void) { printf("  deep3: fatal error -> longjmp back\n"); longjmp(env, 42); }
static void deep2(void) { deep3(); printf("  deep2: NOT reached\n"); }
static void deep1(void) { deep2(); printf("  deep1: NOT reached\n"); }

int main(void) {
    int r = setjmp(env);                    /* simdi 0 doner; sonra longjmp degerini */
    if (r == 0) {
        printf("setjmp returned 0 (saved context); descending...\n");
        deep1();
        printf("after deep1: NOT reached\n");
    } else {
        printf("setjmp returned %d (via longjmp): recovered, skipping 3 frames\n", r);
    }
    return 0;
}
