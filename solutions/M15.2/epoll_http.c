/* epoll_http.c — M15.2 Bolum 11 MINI-PROJE: eszamanli bir epoll HTTP/1.1 sunucusu.
 *
 * Tier 5'in ag ayaginin capstone'u: TEK thread, bir epoll olay dongusu, cok
 * sayida es zamanli HTTP istemcisi. Ogrenilen her seyi birlestirir:
 *   - non-blocking dinleyici + istemciler (M15.2)          -> asla durmaz
 *   - epoll hazirligi, O(ready) dispatch                   -> olceklenir (C10K)
 *   - "\r\n\r\n"e kadar baglanti-basi read tampon          -> framing (M15.1)
 *   - istek-satiri tokenize                                -> ayristirma (M12.4)
 *   - baglanti-basi son-tarih                              -> Slowloris savunmasi (Bolum 8)
 *   - Content-Length ile iyi-bicimli yanit                 -> dogru HTTP
 *
 * Her baglanti kendi durum struct'ini (tampon + son-tarih) tasir; boylece cok
 * sayida read'e yayilmis kismi istekler guvenle ic ice gecer. Yazdirilan porta
 * karsi gercek curl ile dogrulanabilir, VE uc forklu eszamanli istemciyle kendi
 * kendini test eder.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            epoll_http.c -o epoll_http
 * Canli: ./epoll_http &  sonra  curl http://127.0.0.1:<port>/path
 */
#define _GNU_SOURCE
#include <errno.h>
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

#define MAXEV   32
#define MAXCONN 1024
#define BUFCAP  4096
#define DEADLINE_MS 2000

static double now_ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
                             return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1e6; }
static void nap(long ms) { struct timespec t = { ms / 1000, (ms % 1000) * 1000000L }; nanosleep(&t, NULL); }

typedef struct {
    int fd;                       /* -1 = bos slot */
    char buf[BUFCAP];
    size_t len;
    double deadline;
} conn_t;

static void set_nonblocking(int fd) { int fl = fcntl(fd, F_GETFL, 0); fcntl(fd, F_SETFL, fl | O_NONBLOCK); }

static conn_t *alloc_conn(conn_t *pool, int fd) {
    for (int i = 0; i < MAXCONN; i++) {
        if (pool[i].fd < 0) {
            pool[i].fd = fd; pool[i].len = 0; pool[i].deadline = now_ms() + DEADLINE_MS;
            return &pool[i];
        }
    }
    return NULL;
}

static void close_conn(int ep, conn_t *c) {
    epoll_ctl(ep, EPOLL_CTL_DEL, c->fd, NULL);
    close(c->fd);
    c->fd = -1;
}

/* 200 yaniti kur ve gonder (Connection: close).
 * Not: bloklamayan fd'de kisa yazma / EAGAIN kuyrugu dusurebilir; uretimde
 * EPOLLOUT kaydedip kaldigi yerden devam edilir (bkz. M19.4 server.c). */
static void respond(int fd, const char *method, const char *path) {
    char body[256];
    int bn = snprintf(body, sizeof body, "Hello %s %s from epoll HTTP server\n", method, path);
    if (bn < 0) return;
    size_t blen = ((size_t)bn >= sizeof body) ? sizeof body - 1 : (size_t)bn;
    char resp[512];
    int rn = snprintf(resp, sizeof resp,
        "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n"
        "Content-Length: %zu\r\nConnection: close\r\n\r\n%s", blen, body);
    if (rn < 0 || (size_t)rn >= sizeof resp) return;
    ssize_t off = 0;
    while (off < rn) {                       /* write_all (M15.1): kisa yazmalari ele al */
        ssize_t w = write(fd, resp + off, (size_t)(rn - off));
        if (w <= 0) break;
        off += w;
    }
}

/* Istek tamamlanip islendiyse 1, hala kismiyse 0, EOF'ta -1 doner. */
static int on_readable(conn_t *c) {
    for (;;) {
        if (c->len >= BUFCAP - 1) return -1;             /* asiri buyuk baslik -> reddet */
        ssize_t r = read(c->fd, c->buf + c->len, BUFCAP - 1 - c->len);
        if (r == 0) return -1;                            /* karsi taraf kapatti */
        if (r < 0) return 0;                              /* EAGAIN: sonra tekrar gel */
        c->len += (size_t)r;
        c->buf[c->len] = '\0';
        if (strstr(c->buf, "\r\n\r\n") != NULL) {         /* baslik blogu tamamlandi */
            char method[8] = {0}, path[256] = {0};
            sscanf(c->buf, "%7s %255s", method, path);
            respond(c->fd, method, path);
            return 1;
        }
    }
}

/* ---- kendi kendini test istemcileri (harici curl ile de calisir) ---- */
static void client(uint16_t port, const char *path) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET; sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    connect(fd, (struct sockaddr *)&sa, sizeof sa);
    char req[128];
    int n = snprintf(req, sizeof req, "GET %s HTTP/1.1\r\nHost: x\r\n\r\n", path);
    write(fd, req, (size_t)n);
    char buf[512] = {0};
    read(fd, buf, sizeof buf - 1);
    char *line_end = strstr(buf, "\r\n");
    if (line_end) { *line_end = '\0'; printf("  client %s -> %s\n", path, buf); }
    fflush(stdout);                  /* _exit oncesi flush: tam-tamponlu cocuk stdout (M13.1) */
    close(fd);
    _exit(0);
}

int main(void) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    if (srv < 0) { perror("socket"); return 1; }
    int yes = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET; sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK); sa.sin_port = htons(0);
    if (bind(srv, (struct sockaddr *)&sa, sizeof sa) < 0) { perror("bind"); close(srv); return 1; }
    if (listen(srv, 64) < 0) { perror("listen"); close(srv); return 1; }
    set_nonblocking(srv);
    socklen_t sl = sizeof sa;
    if (getsockname(srv, (struct sockaddr *)&sa, &sl) < 0) { perror("getsockname"); close(srv); return 1; }
    uint16_t port = ntohs(sa.sin_port);
    printf("epoll_http: http://127.0.0.1:%u  (curl-testable)\n", port);
    fflush(stdout);                  /* fork ONCESI bosalt ki cocuklar yeniden yaymasin (M13.1) */

    /* Kendini dogrulamak icin uc eszamanli istemci. */
    const char *paths[] = { "/a", "/b", "/c" };
    int forked = 0;
    for (int i = 0; i < 3; i++) {
        pid_t k = fork();
        if (k < 0) { perror("fork"); break; }
        if (k == 0) { close(srv); nap(10 * i); client(port, paths[i]); }
        forked++;
    }

    /* Havuzu heap'te ayir (~4.2 MB tipik stack marjini asar). */
    conn_t *pool = calloc((size_t)MAXCONN, sizeof *pool);
    if (pool == NULL) {
        perror("calloc");
        close(srv);
        for (int i = 0; i < forked; i++) wait(NULL);
        return 1;
    }
    for (int i = 0; i < MAXCONN; i++) pool[i].fd = -1;

    int ep = epoll_create1(EPOLL_CLOEXEC);
    if (ep < 0) {
        perror("epoll_create1");
        free(pool);
        close(srv);
        for (int i = 0; i < forked; i++) wait(NULL);
        return 1;
    }
    struct epoll_event lev = { .events = EPOLLIN, .data = { .fd = srv } };
    if (epoll_ctl(ep, EPOLL_CTL_ADD, srv, &lev) < 0) {
        perror("epoll_ctl");
        close(ep);
        free(pool);
        close(srv);
        for (int i = 0; i < forked; i++) wait(NULL);
        return 1;
    }

    int served = 0;
    while (served < forked) {
        struct epoll_event events[MAXEV];
        int n = epoll_wait(ep, events, MAXEV, 200);
        if (n < 0) {
            if (errno == EINTR) continue;
            perror("epoll_wait");
            break;
        }
        for (int i = 0; i < n; i++) {
            if (events[i].data.fd == srv) {
                for (;;) {                                /* accept kuyrugunu bosalt */
                    int conn = accept(srv, NULL, NULL);
                    if (conn < 0) break;                  /* EAGAIN: bekleyen kalmadi */
                    set_nonblocking(conn);
                    conn_t *c = alloc_conn(pool, conn);
                    if (!c) { close(conn); continue; }
                    struct epoll_event ce = { .events = EPOLLIN, .data = { .ptr = c } };
                    if (epoll_ctl(ep, EPOLL_CTL_ADD, conn, &ce) < 0) {
                        close(conn);
                        c->fd = -1;
                    }
                }
            } else {
                conn_t *c = events[i].data.ptr;
                int st = on_readable(c);
                if (st == 1) { served++; close_conn(ep, c); }
                else if (st == -1) { close_conn(ep, c); }
            }
        }
        /* son-tarih supurmesi (Slowloris korumasi) */
        double t = now_ms();
        for (int i = 0; i < MAXCONN; i++)
            if (pool[i].fd >= 0 && t > pool[i].deadline) close_conn(ep, &pool[i]);
    }
    for (int i = 0; i < MAXCONN; i++) {
        if (pool[i].fd >= 0) close_conn(ep, &pool[i]);
    }
    close(ep); close(srv);
    free(pool);
    for (int i = 0; i < forked; i++) wait(NULL);
    printf("=> served %d concurrent HTTP requests in ONE epoll thread\n", served);
    return 0;
}
