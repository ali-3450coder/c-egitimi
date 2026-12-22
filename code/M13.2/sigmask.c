/* sigmask.c - bir kritik bolgeyi korumak icin sinyalleri bloklamak. sigprocmask()
 * sinyalleri surecin bloklu kumesine ekler; bloklu iken yukseltilen bir sinyal
 * PENDING (bekleyen) olur ve yalnizca blogu kalktiktan sonra teslim edilir. Bir
 * diziyi bir sinyale karsi atomik yapman boyle olur (ortada hicbir handler
 * calismaz). SIGINT'i blokluyoruz, yukseltiyoruz (handler CALISMAZ), pending
 * oldugunu dogruluyoruz, sonra blogu kaldirip tetiklenmesini izliyoruz. M13.2.
 * [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <signal.h>
#include <string.h>

static volatile sig_atomic_t g_got = 0;
static void on_int(int sig) { (void)sig; g_got = 1; }

int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_int;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    sigset_t block, old;
    sigemptyset(&block);
    sigaddset(&block, SIGINT);
    sigprocmask(SIG_BLOCK, &block, &old);        /* kritik bolgeye gir */

    printf("critical section: SIGINT blocked; raising SIGINT...\n");
    raise(SIGINT);                               /* pending olur, handler ertelenir */
    printf("  handler ran inside critical section? g_got=%d (expect 0)\n", (int)g_got);

    sigset_t pend;
    sigpending(&pend);
    printf("  SIGINT pending while blocked? %s\n",
           sigismember(&pend, SIGINT) ? "yes" : "no");

    sigprocmask(SIG_SETMASK, &old, NULL);        /* kritik bolgeden cik -> teslim et */
    printf("after unblock: g_got=%d (handler now delivered)\n", (int)g_got);
    return 0;
}
