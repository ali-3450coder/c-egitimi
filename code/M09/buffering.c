/* buffering.c - stdio stream'leri TAMPONLUDUR: bir yazma, tampon dolana kadar,
 * ya da sen fflush() ya da fclose() cagirana kadar bellekteki bir tamponda
 * bekleyebilir. Tam tamponlamayi zorlar, veri yazar ve stat() ile diskteki
 * dosyanin, fflush tamponu cekirdege itene kadar hala BOS oldugunu kanitlariz.
 * Modlar: _IOFBF tam (dosya/pipe icin varsayilan), _IOLBF satir (tty icin
 * varsayilan), _IONBF yok (her yazma -> syscall). Neden onemli: gozlemledigin
 * "yazildi" ani ile verinin diske ulastigi an farklidir. M09 Bolum 3/Bolum 9.
 * [PLATFORM: POSIX stat] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#define FNAME "m09_buffering.tmp"

static long on_disk_size(const char *path)
{
    struct stat st;
    if (stat(path, &st) != 0) {
        return -1;
    }
    return (long)st.st_size;
}

int main(void)
{
    FILE *f = fopen(FNAME, "wb");
    if (f == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char buf[BUFSIZ];                         /* stream'den daha uzun yasamali */
    if (setvbuf(f, buf, _IOFBF, sizeof buf) != 0) {
        perror("setvbuf");
        fclose(f);
        return EXIT_FAILURE;
    }

    fputs("buffered data", f);                /* 13 bayt -> tampona gider */
    printf("after write, before fflush: on-disk size = %ld\n",
           on_disk_size(FNAME));

    fflush(f);                                /* tamponu cekirdege it */
    printf("after fflush:               on-disk size = %ld\n",
           on_disk_size(FNAME));

    fclose(f);
    remove(FNAME);
    return 0;
}
