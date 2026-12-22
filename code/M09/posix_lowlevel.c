/* posix_lowlevel.c - stdio'nun altindaki dusuk seviyeli, TAMPONSUZ I/O katmani:
 * open/write/read/lseek/close, tamsayi dosya tanimlayicilari uzerinde calisir ve
 * syscall'lara neredeyse 1:1 eslesir. FILE* yok, tamponlama yok. Onemli olan,
 * read/write istenenden DAHA AZ bayt aktarabilir, bu yuzden saglam kod dongu
 * yapar (bkz. safecp.c). M09 Bolum 5. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define FNAME "m09_lowlevel.tmp"

int main(void)
{
    int fd = open(FNAME, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    const char *msg = "raw fd write";
    ssize_t w = write(fd, msg, strlen(msg));
    if (w < 0) {
        perror("write");
        close(fd);
        return EXIT_FAILURE;
    }

    if (lseek(fd, 0, SEEK_SET) < 0) {        /* basa geri sar */
        perror("lseek");
        close(fd);
        return EXIT_FAILURE;
    }

    char buf[32];
    ssize_t r = read(fd, buf, sizeof buf - 1);
    if (r < 0) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }
    buf[r] = '\0';

    printf("wrote %zd bytes, read %zd: '%s'\n", w, r, buf);
    close(fd);
    remove(FNAME);
    return 0;
}
