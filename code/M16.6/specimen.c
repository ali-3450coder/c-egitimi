/* specimen.c — M16.6 Bolum 5: analiz edilecek ZARARSIZ "ornek" (specimen).
 *
 * ETIK CERCEVE: Bu modul YALNIZCA savunma/analiz cercevesindedir.
 * Bu program bir "supheli binary"yi TEMSIL eder; gercekte tamamen zararsizdir (yalnizca
 * dosya okur, string yazar, hesap yapar). Amac: bu binary'yi statik (readelf/objdump/
 * strings/nm) ve dinamik (gdb) araclarla NASIL COZUMLERIZ ogrenmek. Calisir zararli
 * uretim adimi VERILMEZ.
 *
 * Bir analistin bu tur bir binary'de arayacagi izler kasitli olarak buraya konmustur:
 *   - Acik-metin string'ler (strings ile gorunur): banner, dosya yolu.
 *   - Bir libc cagri deseni (fopen/fread) — ltrace/gdb ile gozlenir.
 *   - Bir "karar" dali (argv'ye gore davranis) — objdump disasm'inde gorunur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            specimen.c -o specimen
 */
#include <stdio.h>
#include <string.h>

/* Disassembly analizinde ayirt edilecek zararsiz byte-toplami yardimcisi.
 * Basarili okumada *ok=1, acma/okuma hatasinda *ok=0 (bos dosyayi ayirir). */
static unsigned checksum_file(const char *path, int *ok) {
    *ok = 0;
    FILE *f = fopen(path, "rb");
    if (!f) {
        return 0;
    }
    unsigned sum = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        sum = (sum + (unsigned)c) & 0xFFFFFFFFu;
    }
    if (!ferror(f)) {
        *ok = 1;
    }
    fclose(f);
    return sum;
}

int main(int argc, char **argv) {
    /* Acik-metin banner: `strings` ciktisinda dogrudan gorunur. */
    puts("specimen v1.0 - benign analysis target");

    const char *target = "/etc/hostname";       /* strings ile gorunen sabit yol */
    if (argc >= 2) {
        target = argv[1];                        /* argv'ye bagli dal (disasm'de cmp/jne) */
    }

    int ok = 0;
    unsigned s = checksum_file(target, &ok);
    if (!ok) {
        printf("could not read: %s\n", target);
        return 1;
    }
    printf("checksum(%s) = 0x%08X\n", target, s);
    return 0;
}
