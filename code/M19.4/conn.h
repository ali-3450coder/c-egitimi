/* conn.h — ehttp baglanti-basi durumu. I/O non-blocking oldugundan, bir istek
 * cok sayida read'e ve bir yanit cok sayida write'a yayilabilir; her baglanti
 * kendi read tamponunu, write tamponu + offset'ini, durumunu ve bir Slowloris
 * son-tarihini tasir; boylece binlerce yarim-bitmis baglanti TEK thread'de
 * guvenle ic ice gecer. M15.1 (kisa read/write), M15.2 (baglanti-basi son-tarih)
 * koprusu. M19.4 Bolum 5. [PLATFORM: Linux/epoll] */
#ifndef EHTTP_CONN_H
#define EHTTP_CONN_H

#include <stddef.h>

#define CONN_BUFCAP  8192

enum conn_state { CONN_READING, CONN_WRITING };

/* Etiket: epoll dongusu tek bir epoll_event.data.ptr'den dinleyiciyi / sinyal
 * pipe'ini / bir baglantiyi ayirt edebilsin diye. */
enum ev_kind { EV_LISTEN, EV_SIGNAL, EV_CONN };

struct conn {
    enum ev_kind    kind;                 /* bir conn icin her zaman EV_CONN */
    int             fd;                   /* -1 = bos slot                  */
    enum conn_state state;
    char            rbuf[CONN_BUFCAP];
    size_t          rlen;
    char            wbuf[CONN_BUFCAP];
    size_t          wlen;
    size_t          woff;                 /* wbuf'un zaten yazilmis bayti    */
    int             keepalive;
    double          deadline;             /* CLOCK_MONOTONIC ms             */
};

double conn_now_ms(void);

/* 'fd' icin bos bir slot bul ve baslat; havuz doluysa NULL. */
struct conn *conn_alloc(struct conn *pool, int nmax, int fd, double deadline_ms);
/* Kalici (kept-alive) bir baglantiyi sonraki istek icin hazirla. */
void conn_reset_for_keepalive(struct conn *c, double deadline_ms);

/* rbuf'a non-blocking read. Okunan bayti (>0), EAGAIN'de 0 (sonra gel), EOF/
 * hatada -1 doner. */
long conn_fill(struct conn *c);
/* wbuf[woff..wlen]'in non-blocking flush'i. 1 bitti, 0 kismi (EAGAIN), hatada -1. */
int conn_flush(struct conn *c);

#endif /* EHTTP_CONN_H */
