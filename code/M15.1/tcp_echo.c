/* tcp_echo.c — M15.1 Bolum 5: tam bloklayan TCP yasam dongusu, kendi kendine yeter.
 *
 * Tek bir program loopback arayuzu uzerinde her iki ucu da gosterir. Ebeveyn
 * SUNUCUdur (socket -> setsockopt(SO_REUSEADDR) -> bind -> listen -> accept ->
 * read/write -> close); forklu bir cocuk ISTEMCIdir (socket -> connect ->
 * write -> read). Sunucu port 0'a bind eder; boylece cekirdek bos bir port secer,
 * sonra onu bir pipe ile cocuga gecirir - sabit-kodlu port yok, kirilganlik yok.
 *
 * Bu kanonik TCP durum makinesidir: baglanti-yonelimli, guvenilir, byte akisi.
 * accept() baglanti icin YENI bir fd doner; dinleyen fd kabul etmeye devam eder.
 * Bloklayan model: bir seferde bir baglanti islenir (neden olceklenmedigi icin
 * blocking_naive.c'ye bak -> M15.2 epoll).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            tcp_echo.c -o tcp_echo
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

static void client(uint16_t port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);          /* 127.0.0.1 */
    if (connect(fd, (struct sockaddr *)&sa, sizeof sa) != 0) { perror("connect"); _exit(1); }

    const char *msg = "hello over TCP";
    write(fd, msg, strlen(msg));
    char buf[64] = {0};
    ssize_t n = read(fd, buf, sizeof buf - 1);             /* geri yankila */
    if (n > 0) printf("client: server echoed \"%s\"\n", buf);
    close(fd);
    _exit(0);
}

int main(void) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    if (srv < 0) { perror("socket"); return 1; }
    int yes = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);  /* TIME_WAIT bind hatasindan kacin */

    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    sa.sin_port = htons(0);                                /* 0 = cekirdek bos port secer */
    if (bind(srv, (struct sockaddr *)&sa, sizeof sa) != 0) { perror("bind"); return 1; }
    if (listen(srv, 16) != 0) { perror("listen"); return 1; }

    socklen_t sl = sizeof sa;
    getsockname(srv, (struct sockaddr *)&sa, &sl);          /* secilen portu ogren */
    uint16_t port = ntohs(sa.sin_port);
    printf("server: listening on 127.0.0.1:%u\n", port);

    pid_t kid = fork();
    if (kid == 0) { close(srv); client(port); }            /* cocuk = istemci */

    struct sockaddr_in cli;
    socklen_t cl = sizeof cli;
    int conn = accept(srv, (struct sockaddr *)&cli, &cl);   /* bu baglanti icin YENI fd */
    if (conn < 0) { perror("accept"); return 1; }

    char buf[64] = {0};
    ssize_t n = read(conn, buf, sizeof buf - 1);
    if (n > 0) { printf("server: received \"%s\", echoing\n", buf); write(conn, buf, (size_t)n); }
    close(conn);
    close(srv);

    int st;
    waitpid(kid, &st, 0);                                   /* istemciyi topla (M13.1) */
    printf("done: TCP echo complete\n");
    return 0;
}
