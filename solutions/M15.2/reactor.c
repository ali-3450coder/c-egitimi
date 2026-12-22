/* reactor.c — M15.2 Bolum 6 Sv4: yeniden-kullanilabilir soyutlama olarak REACTOR deseni.
 *
 * Yukaridaki her epoll sunucusu dispatch'ini sabit-kodlar. Reactor deseni bunu
 * disari cikarir: kucuk bir olay-dongusu cekirdegi epoll ornegine ve bir handler
 * tablosuna (fd -> callback + kullanici verisi) sahiptir. Bir fd'yi bir
 * callback ile KAYDEDERSIN; dongu fd hazir oldugunda onu cagirir. libevent/libuv
 * ve production sunucularinin I/O'yu tam olarak boyle yapilandirdigi budur -
 * uygulama dongu degil callback yazar.
 *
 * Iki kayitli handler ile gosterildi: callback'i baglanti kabul edip kaydeden
 * bir dinleyen soket ve echo yapan baglanti-basi callback'ler. Tek thread,
 * bsbutun callback-guduml, uc forklu istemci.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            reactor.c -o reactor
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <sys/wait.h>

#define MAXEV 16

struct reactor;
typedef void (*ev_cb)(struct reactor *r, int fd, void *ud);

typedef struct { int fd; ev_cb cb; void *ud; } handler;

typedef struct reactor {
    int ep;
    handler handlers[64];
    int nh;
    int active;                  /* bekleyen is; dongu > 0 iken calisir */
} reactor;

static void reactor_init(reactor *r) { r->ep = epoll_create1(0); r->nh = 0; r->active = 0; }

/* fd'yi bir hazirlik callback'i ile kaydet. */
static void reactor_add(reactor *r, int fd, ev_cb cb, void *ud) {
    r->handlers[r->nh].fd = fd; r->handlers[r->nh].cb = cb; r->handlers[r->nh].ud = ud;
    struct epoll_event ev = { .events = EPOLLIN, .data = { .ptr = &r->handlers[r->nh] } };
    epoll_ctl(r->ep, EPOLL_CTL_ADD, fd, &ev);
    r->nh++;
}

static void reactor_del(reactor *r, int fd) { epoll_ctl(r->ep, EPOLL_CTL_DEL, fd, NULL); }

/* Dongu cekirdegi: bekle, sonra hazir fd'nin callback'ini cagir. */
static void reactor_run(reactor *r) {
    struct epoll_event events[MAXEV];
    while (r->active > 0) {
        int n = epoll_wait(r->ep, events, MAXEV, 2000);
        if (n <= 0) break;
        for (int i = 0; i < n; i++) {
            handler *h = events[i].data.ptr;
            h->cb(r, h->fd, h->ud);            /* uygulama mantigi burada yasar */
        }
    }
}

/* ---- uygulama callback'leri ---- */
static void on_conn(reactor *r, int fd, void *ud) {
    (void)ud;
    char buf[32] = {0};
    ssize_t n = read(fd, buf, sizeof buf - 1);
    if (n > 0) { printf("  reactor echoed \"%s\"\n", buf); write(fd, buf, (size_t)n); }
    reactor_del(r, fd);
    close(fd);
    r->active--;                                /* bir istek tamamlandi */
}

static void on_accept(reactor *r, int fd, void *ud) {
    (void)ud;
    int conn = accept(fd, NULL, NULL);
    if (conn >= 0) reactor_add(r, conn, on_conn, NULL);
}

static void client(uint16_t port, int id) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET; sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    connect(fd, (struct sockaddr *)&sa, sizeof sa);
    char m[16]; int n = snprintf(m, sizeof m, "req%d", id);
    write(fd, m, (size_t)n);
    char b[32]; read(fd, b, sizeof b);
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

    for (int i = 0; i < 3; i++) { pid_t k = fork(); if (k == 0) { close(srv); client(port, i); } }

    reactor r;
    reactor_init(&r);
    r.active = 3;                                /* 3 istek bekle */
    reactor_add(&r, srv, on_accept, NULL);       /* dinleyiciyi kaydet */
    reactor_run(&r);

    close(r.ep);
    close(srv);
    for (int i = 0; i < 3; i++) wait(NULL);
    printf("=> reactor dispatched all connections via callbacks (one thread, no hard-coded loop)\n");
    return 0;
}
