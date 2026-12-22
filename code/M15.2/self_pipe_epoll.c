/* self_pipe_epoll.c - M15.2 Bolum 5: epoll OLAYI OLARAK sinyaller (M13.2'yi
 * tamamlar).
 *
 * Bir olay dongusu sinyallere (temiz kapanis icin SIGTERM, toplanan isciler
 * icin SIGCHLD) klasik yaris OLMADAN tepki vermek zorundadir: aksi halde tam
 * epoll_wait oncesinde gelen bir sinyal, sonraki olaya kadar kacirilirdi. M13.2
 * self-pipe hilesini tanitti; burada bu, epoll ile dongenin kapanisidir.
 * async-signal-safe handler, okuma ucu epoll'e kayitli bir pipe'a bir bayt
 * write() eder; boylece bir sinyal basitce okunabilir baska bir fd olur -
 * soketlerle ayni dongude, yarissiz ve handler icinde guvensiz is yapmadan
 * islenir.
 *
 * (Modern Linux ayni etki icin signalfd() da sunar; self-pipe hilesi tasinabilir
 * klasiktir ve mekanizmanin en net anlatimidir.)
 *
 * Derleme: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            self_pipe_epoll.c -o self_pipe_epoll
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/epoll.h>

static int g_sig_wr = -1;

static void on_signal(int sig) {
    (void)sig;
    char b = 1;
    ssize_t n = write(g_sig_wr, &b, 1);   /* write() async-signal-safe (M13.2) */
    (void)n;
}

int main(void) {
    int p[2];
    if (pipe(p) != 0) { perror("pipe"); return 1; }
    g_sig_wr = p[1];
    int fl = fcntl(p[1], F_GETFL, 0);
    fcntl(p[1], F_SETFL, fl | O_NONBLOCK);  /* handler asla bloklamamali */

    struct sigaction act;
    memset(&act, 0, sizeof act);
    act.sa_handler = on_signal;
    sigemptyset(&act.sa_mask);
    act.sa_flags = SA_RESTART;
    sigaction(SIGUSR1, &act, NULL);
    sigaction(SIGTERM, &act, NULL);

    int ep = epoll_create1(0);
    struct epoll_event ev = { .events = EPOLLIN, .data = { .fd = p[0] } };
    epoll_ctl(ep, EPOLL_CTL_ADD, p[0], &ev);  /* sinyal pipe soketlerin yaninda durur */

    printf("event loop: epoll_wait()ing on the signal pipe; raising SIGUSR1...\n");
    raise(SIGUSR1);                            /* handler pipe icine yazar */

    struct epoll_event out;
    int n = epoll_wait(ep, &out, 1, 1000);
    if (n > 0 && out.data.fd == p[0]) {
        char b;
        ssize_t r = read(p[0], &b, 1);         /* uyandirmayi tuket */
        (void)r;
        printf("epoll woke on the signal pipe -> signal handled IN the event loop (no race)\n");
    } else {
        printf("epoll_wait timed out (unexpected)\n");
    }
    close(ep); close(p[0]); close(p[1]);
    return 0;
}
