/* blocking_naive.c — M15.1 Bolum 5 NAIF / Bolum 8: tek-thread'li bloklayan bir sunucu
 * neden olceklenmez - ve neden bir hizmet-reddi hedefidir.
 *
 * KASITLI NAIF. Sunucu, bir sonrakini accept() etmeden ONCE BIR baglantiyi
 * kabul edip tumuyle isler. Iki istemci baglariz: YAVAS biri (once baglanir,
 * sonra gondermeden once ~300 ms oyalanir) ve HIZLI biri (aninda hazir). Hizli
 * istemci yavasin arkasinda beklemeye zorlanir - head-of-line blocking - cunku
 * tek thread yavas soketteki read()'te takilidir.
 *
 * Bu tam olarak SLOWLORIS saldiri yuzeyidir (Bolum 8): bir avuc kasitli-yavas
 * istemci her sunucu thread'ini tekelleyip, neredeyse hic saldirgan bant genisligi
 * olmadan herkese hizmeti reddeder. Cozum eszamanliliktir (thread-per-conn,
 * concurrent_server.c) ve/veya non-blocking multiplexing (epoll, M15.2) arti
 * timeout'lar.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            blocking_naive.c -o blocking_naive
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

static double now(void) {
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}
static void nap(long ms) { struct timespec t = { ms / 1000, (ms % 1000) * 1000000L }; nanosleep(&t, NULL); }

static void client(uint16_t port, long delay_ms, const char *tag) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons(port);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    connect(fd, (struct sockaddr *)&sa, sizeof sa);
    nap(delay_ms);                          /* yavas istemci gondermeden ONCE oyalanir */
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

    double t0 = now();
    pid_t slow = fork();
    if (slow == 0) { close(srv); client(port, 300, "SLOW"); }   /* once baglanir, 300ms oyalanir */
    nap(20);                                 /* SLOW'un FAST'ten once baglanmasini sagla */
    pid_t fast = fork();
    if (fast == 0) { close(srv); client(port, 0, "FAST"); }     /* aninda hazir */

    /* Seri bloklayan isleyici: bir baglanti tumuyle, sonra sonraki. */
    for (int i = 0; i < 2; i++) {
        int conn = accept(srv, NULL, NULL);
        char buf[32] = {0};
        ssize_t n = read(conn, buf, sizeof buf - 1);            /* yavas istemcide BLOKLAR */
        double done = now() - t0;
        if (n > 0) printf("server handled \"%s\" at t=%.2fs\n", buf, done);
        write(conn, "ok", 2);
        close(conn);
    }
    close(srv);
    waitpid(slow, NULL, 0);
    waitpid(fast, NULL, 0);
    printf("=> FAST was served only AFTER SLOW (head-of-line blocking) -> needs concurrency (M15.2)\n");
    return 0;
}
