/* mem_safety_bridge.c — M20: C'nin SANA onlettirdigi, Rust/Zig'in senin yerine
 * zorladigi bellek-guvenligi sinifi.
 *
 * M20'nin dil koprusunun butun amaci: M05 (pointer/dangling), M07 (heap/UAF) ve
 * M16 (exploitation) boyunca ELLE ogrendigin disiplin, tam olarak bellek-guvenli
 * dillerin otomatiklestirdigi seydir. Bu C use-after-free'i hicbir uyari olmadan
 * derlenir ve yalnizca CALISMA ANINDA yanlis davranir (ASan yakalar). Esdegeri:
 *   - Rust:  deger free'de dusurulur (drop); sonra kullanmak bir DERLEME hatasidir
 *            (borrow checker / move semantigi). Runtime maliyeti yok.
 *   - Zig:   Debug/ReleaseSafe build'leri free edilen bellegi zehirler ve yeniden
 *            kullanimi tuzaga dusurur; ReleaseFast kontrolleri dusurur (odunlesmeyi
 *            sen secersin).
 *   - C:     senin yerine hicbir sey kontrol etmez - isaretciyi NULL yaparsin,
 *            sinirlari sen tutarsin, ASan/valgrind sen calistirirsin. O elle
 *            disiplin, bu mufredatin insa ettigi becerinin TA KENDISIDIR.
 *
 * Build (guvenli yol, temiz):  gcc -std=c17 -Wall -Wextra -Werror ... (varsayilan main)
 * Build (bug yolu, ASan):      gcc -fsanitize=address ...  MSB_BUG=1 ./a.out
 * [PLATFORM: tasinabilir ISO C17] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Elle C disiplini: free-sonra-NULL ki sonraki bir kullanim sessiz bir
 * use-after-free (istismar edilebilir) yerine guvenli bir NULL deref (crash)
 * olsun. M05/M07 dersi. */
static void safe_c_discipline(void)
{
    char *p = malloc(16);
    if (p == NULL) { return; }
    memcpy(p, "owned", 6);
    printf("safe C : used \"%s\", freeing and NULLing\n", p);
    free(p);
    p = NULL;                     /* artik basibos bir kullanim bozmak yerine fault verir */
    printf("safe C : pointer is now %s\n", p == NULL ? "NULL (guarded)" : "dangling");
}

/* NAIF: Rust/Zig'in urune gondermene izin vermeyecegi use-after-free. Temiz
 * derlenir; onu yalnizca ASan/valgrind calisma aninda aciga cikarir. Varsayilan
 * calistirma sanitizer/valgrind-temiz kalsin diye bir env degiskeniyle korunur
 * (M05/M16.2 paterni). */
static void use_after_free_bug(void)
{
    char *p = malloc(16);
    if (p == NULL) { return; }
    memcpy(p, "owned", 6);
    free(p);
    /* UB: free edilen bellegi okumak. p[0] load'u BIZIM (enstrumante) kodumuzda,
     * bu yuzden ASan burada heap-use-after-free raporlar. Rust bunu derleme
     * aninda reddeder. */
    char first = p[0];
    printf("BUG    : after free, first byte reads as %d\n", (int)first);
}

int main(void)
{
    safe_c_discipline();
    if (getenv("MSB_BUG") != NULL) {
        use_after_free_bug();     /* yakalandigini gormek icin ASan altinda calistir */
    } else {
        printf("hint   : MSB_BUG=1 (under ASan) to see the use-after-free caught\n");
    }
    return 0;
}
