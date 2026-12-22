/* sig_unsafe_naive.c - NAIF / GUVENLIK: bir signal handler icinde printf() ve
 * malloc() cagirmak. Bunlar async-signal-safe DEGILDIR. Sinyal, ana program dahili
 * kilidini tutarak printf/malloc icindeyken gelirse, handler'in onlara yeniden
 * girmesi DEADLOCK yapar ya da heap'i bozar. Kucuk bir gosterimde genellikle
 * "calisir", tam da yaris nadir oldugu icin - ki onu olumcul yapan da budur.
 * Bu, CVE-2024-6387 "regreSSHion" arkasindaki hata sinifidir (OpenSSH pre-auth RCE:
 * bir SIGALRM handler'i async-signal-unsafe fonksiyonlar cagirdi). GUVENLI bicim:
 * async_safety.c. M13.2. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>

static void on_sig_unsafe(int sig) {
    /* BUNU YAPMA - printf ve malloc async-signal-safe degildir: */
    printf("[handler] caught signal %d using printf (UNSAFE)\n", sig);
    char *p = malloc(16);                    /* malloc kilidi reentrancy tehlikesi */
    if (p) { memset(p, 0, 16); free(p); }
}

int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_sig_unsafe;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGUSR1, &sa, NULL);

    printf("main: raising SIGUSR1 (handler uses UNSAFE printf/malloc)\n");
    raise(SIGUSR1);
    printf("main: it happened to work here, but this is undefined behavior (see Bolum 8)\n");
    return 0;
}
