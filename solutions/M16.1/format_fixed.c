/* format_fixed.c — M16.1 Bolum 6 Sv4: format-string bug'lari icin tek-karakterlik cozum.
 *
 * ETIK CERCEVE (Bolum 12): savunmaci - dogru desen.
 *
 * format_read.c / format_write.c, printf(user)'in HEM bir info-leak HEM bir write
 * primitive oldugunu gostermisti. Cozum, guvenilmez veriyi ASLA format string
 * yapmamaktir: onu bir %s ARGUMANI olarak gecir. Bu dosya yanlis ve dogru
 * desenleri zitlar ve derleyicinin yanlisi -Wformat-security ile yakaladigini
 * gosterir; boylece bug build aninda - mumkun olan en ucuz yerde - durdurulur.
 *
 *   YANLIS: printf(user);            // user format'i kontrol eder -> leak/write
 *   DOGRU:  printf("%s", user);      // user veridir; format guvenilir bir literal
 *   DOGRU:  fputs(user, stdout);     // hic format yorumu yok
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -Wformat-security format_fixed.c -o format_fixed
 */
#include <stdio.h>

/* Guvenli loglama yardimcisi: format HER ZAMAN derleme-zamani bir literaldir;
 * cagiranin guvenilmez metni yalnizca bir arguman olabilir. */
static void log_line(const char *level, const char *untrusted_msg) {
    printf("[%s] %s\n", level, untrusted_msg);     /* %s -> veri, asla format */
}

int main(int argc, char **argv) {
    const char *user = (argc > 1) ? argv[1] : "%p %p %p (this stays literal text)";

    /* "%p %p %p" gibi dusmanca girdi bile aynen basilir - o veridir. */
    printf("%s\n", user);          /* DOGRU */
    fputs(user, stdout);           /* DOGRU */
    fputc('\n', stdout);
    log_line("INFO", user);        /* DOGRU: guvenilmez metin bir arguman */

    printf("=> hostile format specifiers printed as literal text -> no leak, no write\n");
    return 0;
}
