/* sigchld_reaper.c - M13.1'in zombie problemine kanonik cozum: cocuklari otomatik
 * reap eden bir SIGCHLD handler'i. Cekirdek bir cocuk durum degistirdiginde SIGCHLD
 * yukseltir; handler HER biten cocugu reap etmek icin waitpid(-1, ..., WNOHANG)
 * dongusune girer (sinyaller birlesebilir, yani bir SIGCHLD birkac olumu kapsayabilir).
 * Handler errno'yu kaydeder/geri yukler, cunku waitpid onu bozabilir (Bolum 7). M13.2.
 * [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <sys/wait.h>

static volatile sig_atomic_t g_reaped = 0;

static void on_sigchld(int sig) {
    (void)sig;
    int saved = errno;                          /* bir handler errno'yu bozmamali */
    while (waitpid(-1, NULL, WNOHANG) > 0)
        g_reaped++;                             /* mevcut olan hepsini reap et, bloklamadan */
    errno = saved;
}

int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;     /* yalnizca cikista, syscall'lari yeniden baslat */
    sigaction(SIGCHLD, &sa, NULL);

    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid == 0) _exit(0);                  /* cocuk hemen cikar */
    }
    printf("parent: 3 children forked; no explicit wait() -- the handler reaps.\n");

    for (int t = 0; t < 100 && g_reaped < 3; t++) {
        struct timespec ts = { 0, 10000000L };   /* 10 ms */
        nanosleep(&ts, NULL);
    }
    printf("reaped via SIGCHLD handler: %d (no zombies left)\n", (int)g_reaped);
    return 0;
}
