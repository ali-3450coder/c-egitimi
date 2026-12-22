/* write_all.c — M15.1 Bolum 5: kisa read/write'lar, 1 numarali soket dogruluk bug'i.
 *
 * Bir soket write()'i istenenden AZ bayt aktarabilir (cekirdek tamponu dolu) ve
 * read() istenenden az doneb (veri parcalar halinde gelir). TCP bir byte
 * AKISIDIR, mesaj siniri degil. "bir write == bir mesaj" ya da "bir read hepsini
 * alir" varsayan kod, yuk altinda ya da buyuk payload'larda sessizce bozuktur.
 *
 * Cozum, her agli programin ihtiyac duydugu iki dongudur: write_all (tum baytlar
 * gonderilene kadar don) ve read_n (n bayt alinana ya da EOF'a kadar don). Ikisi
 * de EINTR'de de yeniden dener (M09/M13.2 koprusu: bir sinyal bloklayan bir
 * syscall'i kesebilir).
 *
 * Burada bir socketpair (surec-ici cift yonlu pipe) uzerinde dogrulandi.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            write_all.c -o write_all
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>

/* Tum tamponu gonder; kisa yazmalar ve EINTR uzerinde don. 0/-1 doner. */
static int write_all(int fd, const void *buf, size_t len) {
    const char *p = buf;
    size_t left = len;
    while (left > 0) {
        ssize_t n = write(fd, p, left);
        if (n < 0) {
            if (errno == EINTR) continue;     /* kesildi: yeniden dene, hicbir sey gonderilmedi */
            return -1;
        }
        p += n;                                /* yazILAN kadar ilerle */
        left -= (size_t)n;
    }
    return 0;
}

/* Tam olarak n bayt oku (ya da temiz EOF'ta daha az). Okunan bayti, ya da -1 doner. */
static ssize_t read_n(int fd, void *buf, size_t n) {
    char *p = buf;
    size_t left = n;
    while (left > 0) {
        ssize_t r = read(fd, p, left);
        if (r < 0) { if (errno == EINTR) continue; return -1; }
        if (r == 0) break;                     /* karsi taraf kapatti: kisa ama gecerli */
        p += r;
        left -= (size_t)r;
    }
    return (ssize_t)(n - left);
}

int main(void) {
    int sv[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) != 0) { perror("socketpair"); return 1; }

    const char msg[] = "the quick brown fox jumps over the lazy dog";
    if (write_all(sv[0], msg, sizeof msg) != 0) { perror("write_all"); return 1; }

    char buf[sizeof msg] = {0};
    ssize_t got = read_n(sv[1], buf, sizeof msg);
    printf("sent %zu bytes, read_n got %zd bytes\n", sizeof msg, got);
    printf("payload intact: %s\n", strcmp(buf, msg) == 0 ? "yes" : "no");

    close(sv[0]);
    close(sv[1]);
    return 0;
}
