/* epoll_echo.c — M15.2 Bolum 5: epoll ile olceklenebilir Linux olay dongusu.
 *
 * epoll, olceklenen poll()'dur: her cagrida her fd'yi yeniden taramak yerine
 * (poll'un O(n)'i), cekirdek bir ilgi kumesi tutar ve epoll_wait YALNIZCA hazir
 * fd'leri doner - O(ready), toplam baglanti sayisindan bagimsiz. Bu, nginx/
 * Redis'in tek thread'de 100k+ baglantiya hizmet vermesinin arkasindaki
 * mekanizmadir (C10K cozumu). Desen:
 *   epoll_create1 -> epoll_ctl(ADD listener) -> loop { epoll_wait;
 *     her hazir fd icin: listener ise -> accept + ADD; degilse -> read/echo }.
 *
 * Kritik olarak, YAVAS bir istemci dongenin ilerlemesini durduramaz: verisi
 * gelene kadar hazir olarak raporlanmaz; boylece digerlerine bu arada hizmet
 * verilir - M15.1'in blocking_naive'inin head-of-line blocking'i SIFIR thread
 * ile ortadan kalkti.
 *
 * Kendi kendine yeter: bir YAVAS + iki HIZLI forklu istemci, hepsi tek thread'de.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            epoll_echo.c -o epoll_echo
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <sys/wait.h>

#define MAXEV 16

static double g_t0;
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
                          return (double)t.tv_sec + (double)t.tv_nsec / 1e9; }
static void nap(long ms) { struct timespec t = { ms / 1000, (ms % 1000) * 1000000L }; nanosleep(&t, NULL); }

static void client(uint16_t port, long delay_ms, const char *tag) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    connect(fd, (struct sockaddr *)&sa, sizeof sa);
    nap(delay_ms);
    write(fd, tag, strlen(tag));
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

    g_t0 = now();
    /* Bir YAVAS istemci once baglanir ve oyalar; iki HIZLI onu izler. */
    pid_t a = fork(); if (a == 0) { close(srv); client(port, 300, "SLOW"); }
    nap(20);
    pid_t b = fork(); if (b == 0) { close(srv); client(port, 0, "FAST1"); }
    pid_t c = fork(); if (c == 0) { close(srv); client(port, 0, "FAST2"); }

    int ep = epoll_create1(0);
    struct epoll_event ev = { .events = EPOLLIN, .data = { .fd = srv } };
    epoll_ctl(ep, EPOLL_CTL_ADD, srv, &ev);

    int served = 0;
    struct epoll_event events[MAXEV];
    while (served < 3) {
        int n = epoll_wait(ep, events, MAXEV, 2000);  /* yalnizca hazir fd'leri doner */
        if (n <= 0) break;
        for (int i = 0; i < n; i++) {
            int fd = events[i].data.fd;
            if (fd == srv) {                            /* listener hazir -> accept */
                int conn = accept(srv, NULL, NULL);
                if (conn >= 0) {
                    struct epoll_event ce = { .events = EPOLLIN, .data = { .fd = conn } };
                    epoll_ctl(ep, EPOLL_CTL_ADD, conn, &ce);
                }
            } else {                                    /* istemci verisi hazir */
                char buf[32] = {0};
                ssize_t rb = read(fd, buf, sizeof buf - 1);
                if (rb > 0) {
                    printf("served \"%s\" at t=%.2fs\n", buf, now() - g_t0);
                    write(fd, buf, (size_t)rb);
                    served++;
                }
                epoll_ctl(ep, EPOLL_CTL_DEL, fd, NULL);
                close(fd);
            }
        }
    }
    close(ep);
    close(srv);
    waitpid(a, NULL, 0); waitpid(b, NULL, 0); waitpid(c, NULL, 0);
    printf("=> one epoll thread served FAST clients immediately, SLOW when ready (no head-of-line)\n");
    return 0;
}
