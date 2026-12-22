/* compiler_breaks_ct.c — M16.5 Bolum 4/Bolum 7: "kaynak sabit-zamanli gorunmesi YETMEZ;
 * uretilen ASSEMBLY sabit-zamanli olmali." Derleyici constant-time niyetini bozabilir.
 *
 * ETIK CERCEVE (Bolum 12): savunma amacli; gercek asm ile kanit.
 *
 * TEZ: `cond ? a : b`'yi bir `if` ile yazarsan, sabit-zamanli olup olmadigi DERLEYICIYE
 * ve OPTIMIZASYON SEVIYESINE kalir:
 *   - -O0'da genelde KOSULLU ATLAMA (jne/je) uretilir -> DAL -> gizli-bagli -> SIZAR.
 *   - -O2'de genelde `cmov` (conditional move, DALSIZ) uretilir -> sizmaz.
 * Yani ayni C kaynagi, bayraga gore guvenli VEYA guvensiz. Guvenligi optimize ediciye
 * EMANET ETME. Maske tabanli surum (select_mask) her seviyede dalsizdir; garantiyi
 * kaynak duzeyinde saglar. DOGRULAMA: uretilen asm'i oku (gcc -S -O2 -masm=intel).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            compiler_breaks_ct.c -o compiler_breaks_ct
 * ASM   : gcc -std=c17 -O2 -S -masm=intel compiler_breaks_ct.c -o -
 */
#include <stdio.h>
#include <stdint.h>

/* Niyet: sabit-zamanli secim. Ama `if` -> guvenlik optimize ediciye BAGLI. */
uint32_t select_if(uint32_t cond, uint32_t a, uint32_t b) {
    if (cond) {
        return a;
    }
    return b;
}

/* Maske tabanli: her optimizasyon seviyesinde DALSIZ. Garanti kaynakta. */
uint32_t select_mask(uint32_t cond, uint32_t a, uint32_t b) {
    uint32_t mask = (uint32_t)0 - cond;   /* {0,1} -> {0x0, 0xFFFFFFFF} */
    return (a & mask) | (b & ~mask);
}

int main(void) {
    /* volatile: derleyici sabit-katlama ile ikisini birden derleme disi birakmasin. */
    volatile uint32_t c = 1, a = 0xAAAA, b = 0xBBBB;
    printf("select_if  (1) = 0x%X\n", select_if(c, a, b));
    printf("select_mask(1) = 0x%X\n", select_mask(c, a, b));
    printf("DERS: select_if'in asm'i -O0'da dal (jne) / -O2'de cmov; select_mask her ikisinde dalsiz.\n");
    return 0;
}
