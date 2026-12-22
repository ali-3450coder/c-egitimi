/* timeout_defense.c — M15.2 Bolum 8: epoll dongusunu Slowloris'e karsi savunma.
 *
 * M15.1'in blocking_naive.c'si yavas bir istemciyle onemsizce DoS ediliyordu.
 * epoll baglanti-basi thread'i kaldirir, ama baglanip sonra damla damla veri
 * gonderen (ya da istegini asla bitirmeyen) yavas bir istemci yine de bir
 * baglanti slotu tuketir. Savunma baglanti-basi bir SON-TARIH (deadline)'tir:
 * epoll_wait bir timeout ile calisir ve her uyanmada, zaman butcesini asip
 * istegini tamamlamamis baglantilari dusururuz. Yavas/atil bir istemci toplanir;
 * hizli olanlar etkilenmez.
 *
 * Kanit: YAVAS bir istemci baglanir ve hicbir sey gondermez; HIZLI bir istemci
 * normal tamamlanir. HIZLI istek servis edilir; YAVAS baglanti sonsuza kadar
 * kalmak yerine son-tarihinde dusurulur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            timeout_defense.c -o timeout_defense
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <sys/wait.h>

#define MAXEV 16
#define MAXCONN 16
#define DEADLINE_MS 200          /* bir baglanti 200ms icinde tamamlanmali */

static double now_ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
                             return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6; }
static void nap(long ms) { struct timespec t = { ms / 1000, (ms % 1000) * 1000000L }; nanosleep(&t, NULL); }

typedef struct { int fd; double deadline; } conn_t;

static void slow_client(uint16_t port) {        /* baglanir, sonra ASLA gondermez */
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET; sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    connect(fd, (struct sockaddr *)&sa, sizeof sa);
    nap(1000);                                   /* son-tarihin cok otesinde atil */
    close(fd);
    _exit(0);
}
static void fast_client(uint16_t port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET; sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    connect(fd, (struct sockaddr *)&sa, sizeof sa);
    write(fd, "GET", 3);
    char b[8]; read(fd, b, sizeof b);
    close(fd);
    _exit(0);
}

int main(void) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET; sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK); sa.sin_port = htons(0);
    bind(srv, (struct sockaddr *)&sa, sizeof sa);
    listen(srv, 16);
    socklen_t sl = sizeof sa;
    getsockname(srv, (struct sockaddr *)&sa, &sl);
    uint16_t port = ntohs(sa.sin_port);

    pid_t s = fork(); if (s == 0) { close(srv); slow_client(port); }
    nap(20);
    pid_t f = fork(); if (f == 0) { close(srv); fast_client(port); }

    int ep = epoll_create1(0);
    struct epoll_event ev = { .events = EPOLLIN, .data = { .fd = srv } };
    epoll_ctl(ep, EPOLL_CTL_ADD, srv, &ev);

    conn_t conns[MAXCONN];
    int nconn = 0;
    int served = 0, dropped = 0;

    while (served + dropped < 2) {
        struct epoll_event events[MAXEV];
        int n = epoll_wait(ep, events, MAXEV, 50);     /* son-tarihleri kontrol icin kisa timeout */
        for (int i = 0; i < n; i++) {
            int fd = events[i].data.fd;
            if (fd == srv) {
                int conn = accept(srv, NULL, NULL);
                if (conn >= 0 && nconn < MAXCONN) {
                    struct epoll_event ce = { .events = EPOLLIN, .data = { .fd = conn } };
                    epoll_ctl(ep, EPOLL_CTL_ADD, conn, &ce);
                    conns[nconn].fd = conn;
                    conns[nconn].deadline = now_ms() + DEADLINE_MS;   /* son-tarihi kur */
                    nconn++;
                }
            } else {
                char buf[32] = {0};
                ssize_t rb = read(fd, buf, sizeof buf - 1);
                if (rb > 0) { write(fd, "ok", 2); printf("served a request (\"%s\")\n", buf); served++; }
                epoll_ctl(ep, EPOLL_CTL_DEL, fd, NULL);
                close(fd);
                for (int k = 0; k < nconn; k++) if (conns[k].fd == fd) conns[k].fd = -1;
            }
        }
        /* Supurme: son-tarihini asan her baglantiyi dusur (Slowloris savunmasi). */
        double t = now_ms();
        for (int k = 0; k < nconn; k++) {
            if (conns[k].fd >= 0 && t > conns[k].deadline) {
                printf("dropped a slow connection at its %dms deadline (Slowloris guard)\n", DEADLINE_MS);
                epoll_ctl(ep, EPOLL_CTL_DEL, conns[k].fd, NULL);
                close(conns[k].fd);
                conns[k].fd = -1;
                dropped++;
            }
        }
    }
    close(ep); close(srv);
    waitpid(s, NULL, 0); waitpid(f, NULL, 0);
    printf("=> served=%d dropped=%d -> per-connection timeout neutralizes Slowloris\n", served, dropped);
    return 0;
}
