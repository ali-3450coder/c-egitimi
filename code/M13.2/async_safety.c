/* async_safety.c - async-signal-safe dunyanin icinde kalan bir signal handler.
 * Bir handler ana programi HERHANGI bir komutta kesebilir, dahili bir kilidi
 * tutarken malloc()/printf()'in ortasi dahil. Yani bir handler yalnizca AS-safe
 * fonksiyonlar cagirabilir (write, _exit, signal-state cagrilari...) - asla
 * printf/malloc/free degil (sig_unsafe_naive.c, Bolum 8). Burada handler write()
 * ile SABIT bir mesaj yazar ve bir bayrak ayarlar; geri kalan her sey main'de
 * kalir. M13.2. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <unistd.h>
#include <string.h>

static volatile sig_atomic_t g_flag = 0;

static void on_sig(int sig) {
    (void)sig;
    static const char msg[] = "[handler] signal caught; write() is AS-safe\n";
    ssize_t n = write(STDOUT_FILENO, msg, sizeof msg - 1);   /* AS-safe cikti */
    (void)n;
    g_flag = 1;
}

int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_sig;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGUSR1, &sa, NULL);

    static const char m1[] = "main: raising SIGUSR1...\n";
    static const char m2[] = "main: real work runs OUTSIDE the handler (flag set)\n";
    ssize_t a = write(STDOUT_FILENO, m1, sizeof m1 - 1); (void)a;
    raise(SIGUSR1);
    ssize_t b = write(STDOUT_FILENO, m2, sizeof m2 - 1); (void)b;
    return g_flag ? 0 : 1;
}
