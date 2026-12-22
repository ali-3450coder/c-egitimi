/* self_pipe.c - M13.2 Bolum 6 Sv4: SELF-PIPE TRICK; tek bir event loop icinde
 * HEM I/O HEM sinyalleri beklemenin klasik yolu.
 *
 * Problem: bir sinyal tam select()/poll() cagrisindan hemen once gelebilir ve
 * select o zaman sonsuza kadar bloklanip onu kacirir (bir race). Cozum: handler
 * pipe'a bir byte yazar; event loop, gercek fd'lerinin yaninda pipe'in okuma
 * ucunu da select() eder. Bir sinyal artik diger okunabilir fd'ler gibi loop'u
 * uyandirir - guvenli, cunku write() async-signal-safe'dir. Yazma ucu non-blocking
 * oldugundan handler asla asili kalmaz. Bu, M15'e (epoll event loop) kopru;
 * modern Linux ayrica signalfd() de sunar.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            self_pipe.c -o self_pipe
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/select.h>

static int g_sig_wr = -1;

static void on_sig(int sig) {
    (void)sig;
    char b = 1;
    ssize_t n = write(g_sig_wr, &b, 1);     /* AS-safe; non-blocking yazma ucu */
    (void)n;
}

int main(void) {
    int p[2];
    if (pipe(p) != 0) { perror("pipe"); return 1; }
    g_sig_wr = p[1];
    int fl = fcntl(p[1], F_GETFL, 0);        /* yazma ucunu non-blocking yap */
    fcntl(p[1], F_SETFL, fl | O_NONBLOCK);

    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_sig;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGUSR1, &sa, NULL);

    printf("self-pipe: event loop select()-ing; raising SIGUSR1...\n");
    raise(SIGUSR1);                          /* handler pipe'in icine yazar */

    fd_set rfds;
    FD_ZERO(&rfds);
    FD_SET(p[0], &rfds);
    int r = select(p[0] + 1, &rfds, NULL, NULL, NULL);
    if (r > 0 && FD_ISSET(p[0], &rfds)) {
        char b;
        ssize_t n = read(p[0], &b, 1);
        (void)n;
        printf("self-pipe: select() woke up -> signal delivered into the loop safely\n");
    }
    close(p[0]);
    close(p[1]);
    return 0;
}
