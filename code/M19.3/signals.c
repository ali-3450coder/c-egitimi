/* signals.c — shell sinyal dispozisyonlari. SIGCHLD handler'i ders kitabi
 * async-signal-safe handler'idir (M13.2): TEK bir sig_atomic_t bayrak yazar ve
 * baska hicbir sey yapmaz - printf yok, malloc yok, waitpid yok. Guvensiz
 * alternatif regreSSHion sinifidir (CVE-2024-6387, Bolum 8). M19.3b Bolum 5. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include "signals.h"
#include <string.h>

volatile sig_atomic_t g_sigchld_flag = 0;

/* AS-safe: bir bayrak ayarla, don. Toplama sonra, prompt'ta olur. */
static void on_sigchld(int sig)
{
    (void)sig;
    g_sigchld_flag = 1;
}

void install_shell_signals(int interactive)
{
    struct sigaction sa;

    /* SIGCHLD -> bayrak. SA_RESTART ki on-plan bir waitpid otomatik surdursun;
     * SA_NOCLDSTOP olmadan cocuklarin ne zaman durdugunu da ogreniriz (is
     * kontrolu bunu ister). */
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGCHLD, &sa, NULL);

    if (interactive) {
        /* Klavye/is-kontrol sinyallerini yok say ki shell'e degil on-plan isine
         * ulassinlar. */
        struct sigaction ign;
        memset(&ign, 0, sizeof ign);
        ign.sa_handler = SIG_IGN;
        sigemptyset(&ign.sa_mask);
        sigaction(SIGINT,  &ign, NULL);
        sigaction(SIGQUIT, &ign, NULL);
        sigaction(SIGTSTP, &ign, NULL);
        sigaction(SIGTTIN, &ign, NULL);
        sigaction(SIGTTOU, &ign, NULL);
    }
}

void install_child_signals(void)
{
    struct sigaction dfl;
    memset(&dfl, 0, sizeof dfl);
    dfl.sa_handler = SIG_DFL;
    sigemptyset(&dfl.sa_mask);
    sigaction(SIGINT,  &dfl, NULL);
    sigaction(SIGQUIT, &dfl, NULL);
    sigaction(SIGTSTP, &dfl, NULL);
    sigaction(SIGTTIN, &dfl, NULL);
    sigaction(SIGTTOU, &dfl, NULL);
    sigaction(SIGCHLD, &dfl, NULL);
}
