/* mmap_io.c - bellek-eslemeli dosya I/O: bir dosyayi mmap(MAP_SHARED) ile adres
 * uzayina esle, sonra onu sade bir bayt dizisi gibi oku/degistir - cekirdek
 * veriyi talep uzerine sayfalar ve kirli sayfalari geri yazar. read/write
 * cagrisi yok; buyuk dosyalar uzerinde rastgele erisim icin idealdir. msync
 * degisiklikleri diske zorlar. M09 Bolum 5/Bolum 9. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/mman.h>

#define FNAME "m09_mmap.tmp"

int main(void)
{
    int fd = open(FNAME, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    const char *init = "hello mmap io";
    size_t len = strlen(init);
    if (write(fd, init, len) != (ssize_t)len) {   /* dosyaya bir boyut ver */
        perror("write");
        close(fd);
        remove(FNAME);
        return EXIT_FAILURE;
    }

    char *map = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        perror("mmap");
        close(fd);
        remove(FNAME);
        return EXIT_FAILURE;
    }
    close(fd);                                /* esleme kendi referansini tutar */

    printf("via mmap, file reads: '%.*s'\n", (int)len, map);

    map[0] = 'H';                             /* DOSYAYI bellek uzerinden degistir */
    if (msync(map, len, MS_SYNC) != 0) {
        perror("msync");
    }
    printf("after map[0]='H':     '%.*s'\n", (int)len, map);

    if (munmap(map, len) != 0) {
        perror("munmap");
    }

    /* degisikligin kalici oldugunu siradan bir okuma ile dogrula */
    FILE *f = fopen(FNAME, "r");
    if (f != NULL) {
        char buf[32];
        size_t n = fread(buf, 1, sizeof buf - 1, f);
        buf[n] = '\0';
        printf("on disk now:          '%s'\n", buf);
        fclose(f);
    }
    remove(FNAME);
    return 0;
}
