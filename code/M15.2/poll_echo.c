/* poll_echo.c — M15.2 Bolum 5: poll() ile multiplexing - tek thread, cok istemci.
 *
 * poll(), select() ile epoll arasindaki tasinabilir ara adimdir. Ona bir {fd,
 * events} dizisi verirsin, o da hangilerinin hazir oldugunu soyler; boylece TEK
 * bir thread hicbirinde bloklamadan cok sayida baglantiya hizmet edebilir -
 * M15.1'in head-of-line blocking'ini thread OLMADAN cozer. Dinleyen soket ayni
 * dizide durur; onda bir POLLIN "yeni istemci kabul et" demektir.
 *
 * poll vs select: poll'un FD_SETSIZE (1024) siniri yoktur ve daha temiz bir API'si vardir.
 * poll vs epoll: poll her cagrida TUM diziyi yeniden tarar -> uyanma basi O(n);
 * epoll cekirdek tarafinda durum tutar ve yalnizca hazir fd'leri doner -> O(ready).
 * Bir avuc fd icin poll iyidir; on binlerce icin epoll gerekir (epoll_echo.c).
 * Ayni reactor fikri, farkli olceklenme.
 *
 * Kendi kendine yeter: 3 forklu istemciye eszamanli hizmet verir, sonra cikar.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            poll_echo.c -o poll_echo
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <poll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define NCLIENTS 3
#define MAXFDS  (NCLIENTS + 1)

static void client(uint16_t port, int id) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    connect(fd, (struct sockaddr *)&sa, sizeof sa);
    char msg[16];
    snprintf(msg, sizeof msg, "client%d", id);
    write(fd, msg, strlen(msg));
    char buf[32] = {0};
    read(fd, buf, sizeof buf - 1);
    close(fd);
    _exit(0);
}

int main(void) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    sa.sin_port = htons(0);
    bind(srv, (struct sockaddr *)&sa, sizeof sa);
    listen(srv, 16);
    socklen_t sl = sizeof sa;
    getsockname(srv, (struct sockaddr *)&sa, &sl);
    uint16_t port = ntohs(sa.sin_port);

    pid_t kids[NCLIENTS];
    for (int i = 0; i < NCLIENTS; i++) {
        kids[i] = fork();
        if (kids[i] == 0) { close(srv); client(port, i); }
    }

    struct pollfd fds[MAXFDS];
    memset(fds, 0, sizeof fds);
    fds[0].fd = srv;
    fds[0].events = POLLIN;             /* index 0 = dinleyen soket */
    int nfds = 1;
    int served = 0;

    while (served < NCLIENTS) {
        int r = poll(fds, (nfds_t)nfds, 2000);   /* HERHANGI bir hazir fd'yi bekle */
        if (r <= 0) break;
        for (int i = 0; i < nfds; i++) {
            if (!(fds[i].revents & POLLIN)) continue;
            if (i == 0) {                          /* yeni baglanti hazir */
                int conn = accept(srv, NULL, NULL);
                if (conn >= 0 && nfds < MAXFDS) {
                    fds[nfds].fd = conn;
                    fds[nfds].events = POLLIN;
                    nfds++;
                }
            } else {                               /* istemci verisi hazir */
                char buf[32] = {0};
                ssize_t n = read(fds[i].fd, buf, sizeof buf - 1);
                if (n > 0) {
                    printf("server echoed \"%s\"\n", buf);
                    write(fds[i].fd, buf, (size_t)n);
                    served++;
                }
                close(fds[i].fd);
                fds[i].fd = -1;                    /* poll negatif fd'leri gormezden gelir */
            }
        }
    }
    close(srv);
    for (int i = 0; i < NCLIENTS; i++) waitpid(kids[i], NULL, 0);
    printf("=> poll() served %d clients in ONE thread (no per-conn thread)\n", served);
    return 0;
}
