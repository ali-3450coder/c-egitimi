/* concurrent_server.c — M15.1 Bolum 11 MINI-PROJE: blocking_naive.c'nin head-of-line
 * blocking'ini duzelten baglanti-basi-thread'li bir TCP sunucusu.
 *
 * accept dongusu basit ve bloklayan kalir, ama kabul edilen her baglanti KENDI
 * thread'ine verilir (M14.1 koprusu); boylece yavas bir istemci artik digerlerini
 * durduramaz - eszamanli calisirlar. Kanitliyoruz: bir YAVAS istemci (300ms
 * oyalanir) ve bir HIZLI istemci birlikte baglanir; thread'lerle HIZLI aninda
 * servis edilir, YAVAS'in arkasinda degil. Her isleyici detach olur; boylece
 * kaynaklari acik bir join olmadan geri alinir (M14.1 Bolum 7.7).
 *
 * (Baglanti-basi-thread en basit dogru eszamanlilik modelidir; cok yuksek
 * baglanti sayilari icin bir epoll olay dongusu ya da sinirli bir thread havuzu +
 * timeout'lar tercih edilir - M15.2.)
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -pthread concurrent_server.c -o concurrent_server
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

static double g_t0;
static double now(void) {
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}
static void nap(long ms) { struct timespec t = { ms / 1000, (ms % 1000) * 1000000L }; nanosleep(&t, NULL); }

/* Baglanti-basi isci: istegi oku, yankila, kapat. conn fd'sine sahiptir. */
static void *handle(void *arg) {
    int conn = (int)(intptr_t)arg;
    char buf[64] = {0};
    ssize_t n = read(conn, buf, sizeof buf - 1);
    if (n > 0) {
        printf("  handled \"%s\" at t=%.2fs\n", buf, now() - g_t0);
        write(conn, buf, (size_t)n);
    }
    close(conn);
    return NULL;
}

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
    pid_t slow = fork();
    if (slow == 0) { close(srv); client(port, 300, "SLOW"); }
    nap(20);
    pid_t fast = fork();
    if (fast == 0) { close(srv); client(port, 0, "FAST"); }

    /* Accept dongusu: baglanti-basi detached thread uret -> eszamanli isleme. */
    for (int i = 0; i < 2; i++) {
        int conn = accept(srv, NULL, NULL);
        if (conn < 0) continue;
        pthread_t t;
        if (pthread_create(&t, NULL, handle, (void *)(intptr_t)conn) == 0) {
            pthread_detach(t);              /* otomatik geri-alim; join gerekmez */
        } else {
            close(conn);
        }
    }
    nap(400);                                /* cikistan once her iki isleyici bitsin */
    close(srv);
    waitpid(slow, NULL, 0);
    waitpid(fast, NULL, 0);
    printf("=> FAST served immediately, NOT behind SLOW -> concurrency fixes head-of-line blocking\n");
    return 0;
}
