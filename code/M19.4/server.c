/* server.c — ehttp: TEK epoll thread'inde eszamanli bir HTTP/1.1 sunucusu.
 *
 * Tier 5'in ag ayaginin (M15) ve son M19 projesinin capstone'u. Sunlari
 * birlestirir: non-blocking bir dinleyici, bir epoll hazirlik dongusu,
 * artimli parser (http.c) tarafindan surulen baglanti-basi bir durum makinesi
 * (conn.c), HTTP/1.1 keep-alive, baglanti-basi bir son-tarih (Slowloris
 * savunmasi, Bolum 8) ve self-pipe hilesiyle (M13.2) SIGINT/SIGTERM'de temiz kapanis.
 *
 * Uc olay kaynagi da - dinleyici, sinyal pipe'i ve her baglanti - ILK alani bir
 * `enum ev_kind` olan bir seye isaret eden epoll_event.data.ptr uzerinden
 * erisilir; boylece tek bir okuma onlari ayirt eder.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion server.c http.c conn.c -o ehttp
 * Run:   ./ehttp [port]     sonra   curl http://127.0.0.1:<port>/hello
 * [PLATFORM: Linux/epoll] */
#define _GNU_SOURCE
#include "http.h"
#include "conn.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>

#define MAXEV       64
#define MAXCONN     1024
#define DEF_DEADLINE_MS 3000.0
#define MAX_DEADLINE_MS 3600000.0

static enum ev_kind g_listen_tag = EV_LISTEN;
static enum ev_kind g_signal_tag = EV_SIGNAL;
static int          g_sig_write  = -1;
static double       g_deadline_ms = DEF_DEADLINE_MS;

/* AS-safe (M13.2): handler yalnizca self-pipe'a bir bayt write() eder. */
static void on_signal(int sig)
{
    (void)sig;
    char b = 1;
    ssize_t r = write(g_sig_write, &b, 1);
    (void)r;
}

static int set_nonblocking(int fd)
{
    int fl = fcntl(fd, F_GETFL, 0);
    if (fl < 0) {
        return -1;
    }
    return fcntl(fd, F_SETFL, fl | O_NONBLOCK);
}

static int make_listen_socket(uint16_t want_port, uint16_t *got_port)
{
    int fd = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0) { perror("socket"); return -1; }
    int yes = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes) < 0) {
        perror("setsockopt");
        close(fd);
        return -1;
    }

    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family      = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    sa.sin_port        = htons(want_port);
    if (bind(fd, (struct sockaddr *)&sa, sizeof sa) < 0) { perror("bind"); close(fd); return -1; }
    if (listen(fd, 128) < 0) { perror("listen"); close(fd); return -1; }
    if (set_nonblocking(fd) < 0) { perror("fcntl"); close(fd); return -1; }

    socklen_t sl = sizeof sa;
    if (getsockname(fd, (struct sockaddr *)&sa, &sl) < 0) {
        perror("getsockname");
        close(fd);
        return -1;
    }
    *got_port = ntohs(sa.sin_port);
    return fd;
}

static int epoll_set(int ep, int op, int fd, uint32_t events, void *ptr)
{
    struct epoll_event ev;
    memset(&ev, 0, sizeof ev);
    ev.events   = events;
    ev.data.ptr = ptr;
    return epoll_ctl(ep, op, fd, &ev);
}

static void close_conn(int ep, struct conn *c)
{
    epoll_ctl(ep, EPOLL_CTL_DEL, c->fd, NULL);
    close(c->fd);
    c->fd = -1;
}

/* Biriken istegi c->wbuf'ta bir yanita cevir. Yazmaya hazirsa 1, daha fazla
 * bayt lazimsa 0, olumcul (kapat) ise -1 doner. */
static int serve_request(struct conn *c)
{
    struct http_request req;
    int pr = http_parse(c->rbuf, c->rlen, &req);
    if (pr == 0) { return 0; }

    int status; const char *reason; int head = 0;
    char body[512];
    int bl;

    if (pr < 0) {
        status = 400; reason = "Bad Request"; c->keepalive = 0;
        bl = snprintf(body, sizeof body, "Bad Request\n");
    } else {
        head = (strcmp(req.method, "HEAD") == 0);
        c->keepalive = req.keepalive;
        if (strcmp(req.method, "GET") != 0 && !head) {
            status = 405; reason = "Method Not Allowed";
            bl = snprintf(body, sizeof body, "Method Not Allowed: %s\n", req.method);
        } else if (strcmp(req.path, "/") == 0 || strcmp(req.path, "/hello") == 0) {
            status = 200; reason = "OK";
            bl = snprintf(body, sizeof body, "Hello from ehttp: %s %s\n",
                          req.method, req.path);
        } else {
            status = 404; reason = "Not Found";
            bl = snprintf(body, sizeof body, "Not Found: %s\n", req.path);
        }
    }
    if (bl < 0) { return -1; }
    size_t blen = ((size_t)bl >= sizeof body) ? sizeof body - 1 : (size_t)bl;

    int rn = http_build_response(c->wbuf, CONN_BUFCAP, status, reason,
                                 "text/plain", body, blen, c->keepalive, head);
    if (rn < 0) { return -1; }
    c->wlen  = (size_t)rn;
    c->woff  = 0;
    c->state = CONN_WRITING;
    return 1;
}

/* Tam bir yanit yazildiktan sonra: keep-alive -> tekrar oku; degilse kapat. */
static void finish_write(int ep, struct conn *c)
{
    if (c->keepalive) {
        conn_reset_for_keepalive(c, g_deadline_ms);
        if (epoll_set(ep, EPOLL_CTL_MOD, c->fd, EPOLLIN, c) < 0) {
            close_conn(ep, c);
        }
    } else {
        close_conn(ep, c);
    }
}

static void handle_readable(int ep, struct conn *c)
{
    for (;;) {
        long r = conn_fill(c);
        if (r < 0) { close_conn(ep, c); return; }   /* EOF / hata / asiri boyut */
        if (r == 0) { break; }                       /* EAGAIN: daha fazlasini bekle */
    }
    /* Kismi okumada deadline uzatilmaz; mutlak istek deadline'i Slowloris
     * istemcilerinin 1 bayt damlatarak slot tutmasini onler.
     * Keep-alive baglantilari conn_reset_for_keepalive() icinde yenilenir. */

    int s = serve_request(c);
    if (s == 0) { return; }                          /* hala kismi */
    if (s < 0) { close_conn(ep, c); return; }

    int fl = conn_flush(c);
    if (fl == 1)      { finish_write(ep, c); }
    else if (fl == 0) {
        if (epoll_set(ep, EPOLL_CTL_MOD, c->fd, EPOLLOUT, c) < 0) {
            close_conn(ep, c);
        }
    }
    else              { close_conn(ep, c); }
}

static void handle_writable(int ep, struct conn *c)
{
    int fl = conn_flush(c);
    if (fl == 1)      { finish_write(ep, c); }
    else if (fl < 0)  { close_conn(ep, c); }
    /* fl == 0: hala kismi, EPOLLOUT icin kurulu kal */
}

static void accept_all(int ep, int srv, struct conn *pool)
{
    for (;;) {
        int fd = accept4(srv, NULL, NULL, SOCK_NONBLOCK | SOCK_CLOEXEC);
        if (fd < 0) { break; }                       /* EAGAIN: kuyruk bosaldi */
        struct conn *c = conn_alloc(pool, MAXCONN, fd, g_deadline_ms);
        if (c == NULL) { close(fd); continue; }      /* havuz dolu: yuku birak */
        if (epoll_set(ep, EPOLL_CTL_ADD, fd, EPOLLIN, c) < 0) {
            close(fd);
            c->fd = -1;
        }
    }
}

static int parse_port(const char *s, uint16_t *out)
{
    if (s == NULL || !isdigit((unsigned char)s[0])) {
        return -1;
    }
    errno = 0;
    char *end = NULL;
    unsigned long v = strtoul(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' || v > 65535UL) {
        return -1;
    }
    *out = (uint16_t)v;
    return 0;
}

static int parse_deadline_ms(const char *s, double *out)
{
    if (s == NULL || *s == '\0') {
        return -1;
    }
    errno = 0;
    char *end = NULL;
    double v = strtod(s, &end);
    /* NaN, Inf, sifir/negatif ve asiri buyuk degerleri reddet. */
    if (errno != 0 || end == s || *end != '\0' || !(v > 0.0 && v <= MAX_DEADLINE_MS)) {
        return -1;
    }
    *out = v;
    return 0;
}

int main(int argc, char **argv)
{
    uint16_t want = 0;
    if (argc > 1 && parse_port(argv[1], &want) != 0) {
        fprintf(stderr, "ehttp: invalid port: %s\n", argv[1]);
        return 1;
    }
    const char *dl = getenv("EHTTP_DEADLINE_MS");
    if (dl != NULL && parse_deadline_ms(dl, &g_deadline_ms) != 0) {
        fprintf(stderr, "ehttp: invalid EHTTP_DEADLINE_MS: %s\n", dl);
        return 1;
    }

    int rc = 1;
    int srv = -1;
    int sigpipe[2] = { -1, -1 };
    int ep = -1;
    struct conn *pool = NULL;

    uint16_t port = 0;
    srv = make_listen_socket(want, &port);
    if (srv < 0) { goto cleanup; }
    printf("ehttp: listening on 127.0.0.1:%u  (curl-testable)\n", (unsigned)port);
    fflush(stdout);

    /* Temiz kapanis icin self-pipe (M13.2). */
    if (pipe2(sigpipe, O_NONBLOCK | O_CLOEXEC) < 0) { perror("pipe2"); goto cleanup; }
    g_sig_write = sigpipe[1];
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGINT, &sa, NULL) < 0 || sigaction(SIGTERM, &sa, NULL) < 0) {
        perror("sigaction");
        goto cleanup;
    }
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        goto cleanup;
    }

    /* Havuzu heap'te tahsis et: MAXCONN * sizeof(struct conn) ~16 MB'dir (baglanti
     * basi iki 8 KB tampon), bu da ~8 MB varsayilan stack'i tasar. Gercek bir
     * sunucu baglanti durumunu tam da bu yuzden heap'te tutar. */
    pool = calloc((size_t)MAXCONN, sizeof *pool);
    if (pool == NULL) { perror("calloc"); goto cleanup; }
    for (int i = 0; i < MAXCONN; i++) { pool[i].fd = -1; }

    ep = epoll_create1(EPOLL_CLOEXEC);
    if (ep < 0) { perror("epoll_create1"); goto cleanup; }
    if (epoll_set(ep, EPOLL_CTL_ADD, srv, EPOLLIN, &g_listen_tag) < 0 ||
        epoll_set(ep, EPOLL_CTL_ADD, sigpipe[0], EPOLLIN, &g_signal_tag) < 0) {
        perror("epoll_ctl");
        goto cleanup;
    }

    int running = 1;
    int loop_err = 0;
    while (running) {
        struct epoll_event evs[MAXEV];
        int n = epoll_wait(ep, evs, MAXEV, 500);
        if (n < 0) {
            if (errno == EINTR) { continue; }
            perror("epoll_wait");
            loop_err = 1;
            break;
        }
        for (int i = 0; i < n; i++) {
            enum ev_kind kind = *(enum ev_kind *)evs[i].data.ptr;
            if (kind == EV_LISTEN) {
                accept_all(ep, srv, pool);
            } else if (kind == EV_SIGNAL) {
                running = 0;                          /* temiz kapanis */
            } else {
                struct conn *c = evs[i].data.ptr;
                if (evs[i].events & (EPOLLHUP | EPOLLERR)) { close_conn(ep, c); continue; }
                if (evs[i].events & EPOLLOUT) { handle_writable(ep, c); }
                else                          { handle_readable(ep, c); }
            }
        }
        /* Slowloris supurmesi: son-tarihini kaciran baglantilari dusur. */
        double t = conn_now_ms();
        for (int i = 0; i < MAXCONN; i++) {
            if (pool[i].fd >= 0 && t > pool[i].deadline) { close_conn(ep, &pool[i]); }
        }
    }

    printf("ehttp: shutting down\n");
    if (!loop_err) {
        rc = 0;
    }

cleanup:
    if (pool != NULL) {
        for (int i = 0; i < MAXCONN; i++) {
            if (pool[i].fd >= 0) {
                if (ep >= 0) { close_conn(ep, &pool[i]); }
                else         { close(pool[i].fd); }
            }
        }
        free(pool);
    }
    if (sigpipe[0] >= 0) { close(sigpipe[0]); }
    if (sigpipe[1] >= 0) { g_sig_write = -1; close(sigpipe[1]); }
    if (ep >= 0)         { close(ep); }
    if (srv >= 0)        { close(srv); }
    return rc;
}
