/* eintr_restart.c - bir sinyal yavas bir sistem cagrisini kestiginde ne olur.
 * Bir handler tarafindan kesilen, bloklanmis bir read() -1/EINTR doner, MEGER handler
 * SA_RESTART ile kurulmus olsun, o durumda cekirdek cagriyi seffafca yeniden baslatir.
 * Durumu alarm() ile zorluyoruz: read() bloklarken SIGALRM tetiklenir; handler bir byte
 * yazar ki YENIDEN BASLATILAN bir read basarili olabilsin. Bu yuzden saglam kod ya
 * SA_RESTART kullanir ya da EINTR uzerinde donguye girer (M09 short-count). M13.2.
 * [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

static int g_pipe_wr = -1;

static void on_alarm(int sig) {
    (void)sig;
    char b = 'x';
    ssize_t n = write(g_pipe_wr, &b, 1);    /* write() async-signal-safe'dir */
    (void)n;
}

static void demo(int restart) {
    int fds[2];
    if (pipe(fds) != 0) { perror("pipe"); return; }
    g_pipe_wr = fds[1];

    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_alarm;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = restart ? SA_RESTART : 0;
    sigaction(SIGALRM, &sa, NULL);

    alarm(1);                               /* 1 saniye icinde SIGALRM */
    char buf;
    errno = 0;
    ssize_t r = read(fds[0], &buf, 1);      /* kesilene kadar bloklar */
    if (r < 0)
        printf("  SA_RESTART=%d: read -> errno=%d (%s)\n", restart, errno,
               errno == EINTR ? "EINTR: interrupted, NOT resumed" : strerror(errno));
    else
        printf("  SA_RESTART=%d: read -> %zd byte ('%c'): auto-resumed\n", restart, r, buf);

    alarm(0);
    close(fds[0]);
    close(fds[1]);
}

int main(void) {
    printf("a slow read() interrupted by SIGALRM:\n");
    demo(0);                                /* SA_RESTART yok -> EINTR */
    demo(1);                                /* SA_RESTART -> read devam eder */
    return 0;
}
