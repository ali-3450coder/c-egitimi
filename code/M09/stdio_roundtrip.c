/* stdio_roundtrip.c - yuksek seviyeli stdio gidis-donusu: bir stream ac, bayt
 * yaz, kapat, tekrar ac, geri oku. HER cagri kontrol edilir: fopen NULL'a karsi,
 * fwrite kisa sayima karsi, fclose ERTELENMIS bir yazma hatasina karsi (tampon
 * kapanista flush edilir, yani close bir hatayi gormek icin son sanstir).
 * M09 Bolum 5. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FNAME "m09_roundtrip.tmp"

int main(void)
{
    /* --- yaz --- */
    FILE *out = fopen(FNAME, "wb");
    if (out == NULL) {
        perror("fopen(w)");
        return EXIT_FAILURE;
    }
    const char *msg = "hello stdio";
    size_t len = strlen(msg);
    if (fwrite(msg, 1, len, out) != len) {       /* kisa yazma -> hata */
        fprintf(stderr, "fwrite: short write\n");
        fclose(out);
        return EXIT_FAILURE;
    }
    if (fclose(out) != 0) {                       /* flush burada olur */
        perror("fclose");
        return EXIT_FAILURE;
    }

    /* --- geri oku --- */
    FILE *in = fopen(FNAME, "rb");
    if (in == NULL) {
        perror("fopen(r)");
        return EXIT_FAILURE;
    }
    char buf[32];
    size_t n = fread(buf, 1, sizeof buf - 1, in);
    buf[n] = '\0';
    if (ferror(in)) {                             /* fread kisa sayim != hata */
        perror("fread");
        fclose(in);
        return EXIT_FAILURE;
    }
    fclose(in);

    printf("wrote %zu bytes, read back %zu: '%s'\n", len, n, buf);
    remove(FNAME);
    return 0;
}
