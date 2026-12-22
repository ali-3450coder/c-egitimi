/* conn.c — conn.h'deki baglanti-basi tamponlama ve non-blocking I/O yardimcilari.
 * Non-blocking bir sokette read()/write() bloklayacak olduklarinda EAGAIN doner;
 * bunu bir hata olarak degil, "epoll hazir dediginde geri gel" olarak ele aliriz.
 * M19.4 Bolum 5. [PLATFORM: Linux/POSIX] */
#define _GNU_SOURCE
#include "conn.h"
#include <string.h>
#include <errno.h>
#include <time.h>
#include <unistd.h>

double conn_now_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1.0e6;
}

struct conn *conn_alloc(struct conn *pool, int nmax, int fd, double deadline_ms)
{
    for (int i = 0; i < nmax; i++) {
        if (pool[i].fd < 0) {
            struct conn *c = &pool[i];
            c->kind      = EV_CONN;
            c->fd        = fd;
            c->state     = CONN_READING;
            c->rlen      = 0;
            c->wlen      = 0;
            c->woff      = 0;
            c->keepalive = 0;
            c->deadline  = conn_now_ms() + deadline_ms;
            return c;
        }
    }
    return NULL;
}

void conn_reset_for_keepalive(struct conn *c, double deadline_ms)
{
    c->state    = CONN_READING;
    c->rlen     = 0;
    c->wlen     = 0;
    c->woff     = 0;
    c->deadline = conn_now_ms() + deadline_ms;
}

long conn_fill(struct conn *c)
{
    if (c->rlen >= CONN_BUFCAP - 1) {
        return -1;                       /* istek basliklari cok buyuk: dusur */
    }
    ssize_t r = read(c->fd, c->rbuf + c->rlen, CONN_BUFCAP - 1 - c->rlen);
    if (r == 0) {
        return -1;                       /* karsi taraf kapatti */
    }
    if (r < 0) {
        return (errno == EAGAIN || errno == EWOULDBLOCK) ? 0 : -1;
    }
    c->rlen += (size_t)r;
    c->rbuf[c->rlen] = '\0';
    return (long)r;
}

int conn_flush(struct conn *c)
{
    while (c->woff < c->wlen) {
        ssize_t w = write(c->fd, c->wbuf + c->woff, c->wlen - c->woff);
        if (w < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) { return 0; }
            return -1;
        }
        c->woff += (size_t)w;
    }
    return 1;                            /* tamamen yazildi */
}
