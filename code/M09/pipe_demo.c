/* pipe_demo.c - bir pipe, iki fd olarak sunulan tek yonlu, cekirdek-ici bir bayt
 * kanalidir: pfd[1]'e yaz, pfd[0]'dan oku. Burada tek bir surec once kucuk bir
 * mesaj yazar sonra okur (~64 KB pipe tamponunun cok altinda, bu yuzden deadlock
 * yok). Gercek kullanim - fork() ile bir surecin digerini beslemesi (IPC) - M13;
 * yazma ucunu kapatmak, okuyucuya EOF'u teslim eden seydir. M09 Bolum 5.
 * [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    int pfd[2];                              /* pfd[0]=okuma ucu, pfd[1]=yazma ucu */
    if (pipe(pfd) != 0) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    const char *msg = "through the pipe";
    ssize_t w = write(pfd[1], msg, strlen(msg));
    if (w < 0) {
        perror("write");
        close(pfd[0]);
        close(pfd[1]);
        return EXIT_FAILURE;
    }
    close(pfd[1]);                           /* yazma ucunu kapat -> okuyucu EOF gorur */

    char buf[64];
    ssize_t r = read(pfd[0], buf, sizeof buf - 1);
    if (r < 0) {
        perror("read");
        close(pfd[0]);
        return EXIT_FAILURE;
    }
    buf[r] = '\0';
    close(pfd[0]);

    printf("piped %zd bytes: '%s'\n", w, buf);
    return 0;
}
