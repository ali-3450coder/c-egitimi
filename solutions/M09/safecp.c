/* safecp.c - M09 Bolum 11 mini-proje: saglam bir dosya kopyalama. Ders sudur:
 * read()/write() istenenden DAHA AZ bayt aktarabilir ve bir sinyal tarafindan
 * kesilebilir (EINTR), bu yuzden dogru kod ikisi icin de DONGU yapar. Tam hata
 * yollari; her fd kapatilir (ve close()'un kendisi de kontrol edilir, cunku
 * ertelenmis bir yazma hatasi orada ortaya cikabilir). Bu, her gercek cp/cat'in
 * cekirdegidir. M09 Bolum 11. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

/* Tam olarak n bayt yaz; kisa yazmalar ve EINTR icin dongu yap. 0 / -1. */
static int write_all(int fd, const char *buf, size_t n)
{
    size_t off = 0;
    while (off < n) {
        ssize_t w = write(fd, buf + off, n - off);
        if (w < 0) {
            if (errno == EINTR) {
                continue;                    /* kesildi -> tekrar dene */
            }
            return -1;
        }
        off += (size_t)w;
    }
    return 0;
}

static int copy_file(const char *src, const char *dst)
{
    int in = open(src, O_RDONLY);
    if (in < 0) {
        return -1;
    }
    int out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0) {
        close(in);
        return -1;
    }

    char buf[4096];
    int rc = 0;
    for (;;) {
        ssize_t r = read(in, buf, sizeof buf);
        if (r < 0) {
            if (errno == EINTR) {
                continue;
            }
            rc = -1;
            break;
        }
        if (r == 0) {
            break;                           /* dosya sonu (EOF) */
        }
        if (write_all(out, buf, (size_t)r) != 0) {
            rc = -1;
            break;
        }
    }

    if (close(out) != 0) {                   /* close bir yazma hatasi bildirebilir */
        rc = -1;
    }
    close(in);
    return rc;
}

int main(void)
{
    const char *src = "m09_src.tmp";
    const char *dst = "m09_dst.tmp";

    /* bir kaynak dosya olustur */
    FILE *f = fopen(src, "w");
    if (f == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    for (int i = 0; i < 1000; i++) {
        fprintf(f, "line %d\n", i);
    }
    fclose(f);

    if (copy_file(src, dst) != 0) {
        perror("copy_file");
        remove(src);
        return EXIT_FAILURE;
    }

    /* kopyayi boyutlari karsilastirarak dogrula */
    long sa = -1, sb = -1;
    FILE *a = fopen(src, "rb");
    if (a != NULL) { fseek(a, 0, SEEK_END); sa = ftell(a); fclose(a); }
    FILE *b = fopen(dst, "rb");
    if (b != NULL) { fseek(b, 0, SEEK_END); sb = ftell(b); fclose(b); }

    printf("copied: src=%ld bytes, dst=%ld bytes, match=%s\n",
           sa, sb, (sa == sb && sa >= 0) ? "yes" : "no");

    remove(src);
    remove(dst);
    return 0;
}
