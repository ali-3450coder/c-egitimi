/* signal_basic.c - signal isleme dogru bicimi: sigaction() ile bir handler kur ve
 * handler'in yalnizca guvenilir sekilde guvenli olan TEK seyi yapmasini sagla -
 * volatile bir sig_atomic_t bayragi ayarla. Gercek is (graceful shutdown), handler
 * icinde DEGIL, ana dongude bayragi fark ettiginde olur. Gosterim deterministik
 * olsun diye sinyali kendimize yukseltiyoruz. M13.2. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <signal.h>
#include <string.h>

static volatile sig_atomic_t g_stop = 0;   /* bir handler'da dokunmasi guvenli tek tip */

static void on_term(int sig) {
    (void)sig;
    g_stop = 1;                             /* async-signal-safe: sadece bir bayrak */
}

int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_term;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGTERM, &sa, NULL) != 0 || sigaction(SIGINT, &sa, NULL) != 0) {
        perror("sigaction");
        return 1;
    }

    printf("running... (raising SIGTERM to self)\n");
    raise(SIGTERM);                         /* deterministik oz-sinyal */

    long iters = 0;
    while (!g_stop) iters++;                 /* gercek isin yerine gecen */
    printf("caught signal -> graceful stop (g_stop=%d, iters before flag=%ld)\n",
           (int)g_stop, iters);
    return 0;
}
