/* udp_echo.c — M15.1 Bolum 5: UDP, baglantisiz datagram modeli.
 *
 * TCP bir baglanti uzerinde guvenilir sirali bir byte akisi iken, UDP at-ve-unut
 * DATAGRAMLARdir: connect/accept yok, teslim garantisi yok, siralama yok, ama
 * mesaj sinirlari KORUNUR (bir sendto == bir recvfrom). Sunucu bir datagram
 * recvfrom() eder VE gonderenin adresini ogrenir, sonra yaniti geri sendto()
 * eder. DNS, metrikler, oyunlar, video icin dogru - bir kayip paketin durmus bir
 * akistan iyi oldugu yerlerde.
 *
 * Loopback uzerinde kendi kendine yeter: ebeveyn = sunucu, forklu cocuk = istemci.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            udp_echo.c -o udp_echo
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
    int fd = socket(AF_INET, SOCK_DGRAM, 0);               /* SOCK_DGRAM = UDP */
    struct sockaddr_in to;
    memset(&to, 0, sizeof to);
    to.sin_family = AF_INET;
    to.sin_port = htons(port);
    to.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    const char *msg = "hello over UDP";
    sendto(fd, msg, strlen(msg), 0, (struct sockaddr *)&to, sizeof to);  /* connect gerekmez */

    char buf[64] = {0};
    ssize_t n = recvfrom(fd, buf, sizeof buf - 1, 0, NULL, NULL);
    if (n > 0) printf("client: server echoed \"%s\"\n", buf);
    close(fd);
    _exit(0);
}

int main(void) {
    int srv = socket(AF_INET, SOCK_DGRAM, 0);
    if (srv < 0) { perror("socket"); return 1; }

    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    sa.sin_port = htons(0);
    if (bind(srv, (struct sockaddr *)&sa, sizeof sa) != 0) { perror("bind"); return 1; }

    socklen_t sl = sizeof sa;
    getsockname(srv, (struct sockaddr *)&sa, &sl);
    uint16_t port = ntohs(sa.sin_port);
    printf("server: UDP socket bound on 127.0.0.1:%u (no listen/accept)\n", port);

    pid_t kid = fork();
    if (kid == 0) { close(srv); client(port); }

    struct sockaddr_in from;                                /* recvfrom gondereni ogrenir */
    socklen_t fl = sizeof from;
    char buf[64] = {0};
    ssize_t n = recvfrom(srv, buf, sizeof buf - 1, 0, (struct sockaddr *)&from, &fl);
    if (n > 0) {
        printf("server: datagram \"%s\" from port %u, echoing\n", buf, ntohs(from.sin_port));
        sendto(srv, buf, (size_t)n, 0, (struct sockaddr *)&from, fl);   /* gonderene yanit ver */
    }
    close(srv);

    int st;
    waitpid(kid, &st, 0);
    printf("done: UDP echo complete\n");
    return 0;
}
