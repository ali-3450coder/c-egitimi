/* asm_probe.c - incelenir, CALISTIRILMAZ. Su komutla derle:
 *     gcc -O2 -S -masm=intel asm_probe.c -o asm_probe.s
 * boylece Rabin-Karp yuvarlanan-hash guncellemesini komut duzeyinde gor:
 * ortalama-durum O(1) kaydirmanin dayandigi modular carp/topla/indirge (M12.3b Bolum 5). */
#include <stddef.h>

#define BASE 256u
#define MOD  1000000007u

/* tek yuvarlanma adimi: bastaki karakterin katkisini dus, yeni karakteri kat. */
unsigned long rk_roll(unsigned long h, unsigned char drop, unsigned char add,
                      unsigned long high) {
    h = (h + MOD - (high * drop) % MOD) % MOD;
    h = (h * BASE + add) % MOD;
    return h;
}
