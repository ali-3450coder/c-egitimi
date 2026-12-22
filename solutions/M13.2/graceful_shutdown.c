/* graceful_shutdown.c - M13.2 Bolum 11 MINI-PROJE: sunucu tarzi bir shutdown loop.
 *
 * Modulu birlestirir: SIGTERM/SIGINT bir stop bayragi ayarlar (ana loop, istek
 * ortasinda olmek yerine kalanlari bosaltip temiz cikar) ve SIGCHLD isci
 * cocuklarini reap eder (M13.1'in zombie cozumu). Her handler yalnizca
 * async-signal-safe is yapar (bayrak + waitpid). Kendimize SIGTERM yukselterek
 * deterministik bicimde surulur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            graceful_shutdown.c -o graceful_shutdown
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <sys/wait.h>

static volatile sig_atomic_t g_stop = 0;
static volatile sig_atomic_t g_reaped = 0;

static void on_stop(int sig)  { (void)sig; g_stop = 1; }
static void on_child(int sig) {
    (void)sig;
    int e = errno;
    while (waitpid(-1, NULL, WNOHANG) > 0) g_reaped++;
    errno = e;
}

static void install(int sig, void (*h)(int), int flags) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = h;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = flags;
    sigaction(sig, &sa, NULL);
}

int main(void) {
    install(SIGTERM, on_stop, 0);
    install(SIGINT,  on_stop, 0);
    install(SIGCHLD, on_child, SA_RESTART | SA_NOCLDSTOP);

    for (int i = 0; i < 3; i++) {
        pid_t p = fork();
        if (p == 0) _exit(0);                    /* kisa omurlu isci */
    }
    printf("server: 3 workers spawned, serving requests...\n");

    raise(SIGTERM);                              /* bir operator durdurmasini simule et */
    long served = 0;
    while (!g_stop) served++;                     /* istek loop'u */
    printf("server: SIGTERM received -> graceful shutdown (served=%ld, draining)\n", served);

    for (int t = 0; t < 100 && g_reaped < 3; t++) {
        struct timespec ts = { 0, 10000000L };
        nanosleep(&ts, NULL);
    }
    printf("server: %d workers reaped, clean exit\n", (int)g_reaped);
    return 0;
}
