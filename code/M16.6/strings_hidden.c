/* strings_hidden.c — M16.6 Bolum 5/Bolum 7: neden `strings` TEK BASINA yetmez.
 *
 * ETIK CERCEVE (Bolum 12): savunma/analiz amacli. Gosterilen teknik (calisma-zamaninda
 * string cozme) zararli yazilimin `strings`'ten SAKLANMAK icin kullandigi en temel
 * yontemdir (obfuscation/packing'in cekirdegi). Burada tamamen ZARARSIZ bir mesaji
 * XOR ile gizleyip calisma aninda cozeriz — amac analistin "statik string yoksa demek ki
 * dinamik analiz/unpack gerekir" refleksini kazanmasi. Zararli payload YOK.
 *
 * ANALIZ DERSI:
 *   - `strings strings_hidden` -> gizli mesaji GORMEZ (byte'lar XOR'lu, basilabilir degil).
 *   - Ama program calisinca mesaj bellekte ACIK hale gelir -> gdb/dinamik analiz yakalar.
 *   Yani statik strings "temiz" gorunen bir binary bile calisma aninda kotu niyet
 *   acabilir; unpack/dinamik analiz bu yuzden sarttir.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            strings_hidden.c -o strings_hidden
 */
#include <stdio.h>
#include <stddef.h>

/* XOR-gizli byte'lar: "hidden-but-benign-message" ^ 0x5A. `strings` bunu okuyamaz. */
static const unsigned char enc[] = {
    0x32,0x33,0x3e,0x3e,0x3f,0x34,0x77,0x38,0x2f,0x2e,0x77,0x38,0x3f,0x34,0x33,0x3d,0x34,
    0x77,0x37,0x3f,0x29,0x29,0x3b,0x3d,0x3f
};

int main(void) {
    unsigned char buf[sizeof enc + 1];
    /* Calisma aninda coz: iste bu noktadan sonra mesaj bellekte ACIK. */
    for (size_t i = 0; i < sizeof enc; i++) {
        buf[i] = (unsigned char)(enc[i] ^ 0x5A);
    }
    buf[sizeof enc] = '\0';

    printf("decoded at runtime: %s\n", buf);
    printf("DERS: `strings` bu mesaji gostermez; ancak dinamik analiz (gdb) bellekte yakalar.\n");
    return 0;
}
