/* signals.h — is-kontrolu icin shell sinyal kurulumu.
 *
 * Shell, etkilesimli is-kontrol sinyallerini (SIGINT, SIGTSTP, SIGTTIN, SIGTTOU,
 * SIGQUIT) YOK SAYMALI ki Ctrl-C / Ctrl-Z shell'in kendisine degil ON-PLAN isine
 * ulassin. Yalnizca bir bayrak ayarlayan async-signal-safe bir SIGCHLD handler
 * kurar (M13.2 disiplini); asil toplama prompt'ta olur. Cocuklar exec'ten once
 * varsayilan dispozisyonlari geri getirir. M19.3b Bolum 5. [PLATFORM: POSIX] */
#ifndef MSH_SIGNALS_H
#define MSH_SIGNALS_H

#include <signal.h>

/* SIGCHLD handler tarafindan ayarlanir; REPL toplamak icin yoklar. AS-safe: yalnizca bayrak. */
extern volatile sig_atomic_t g_sigchld_flag;

/* Shell dispozisyonlarini kur. 'interactive' ise is-kontrol sinyallerini yok say;
 * her durumda SIGCHLD handler'ini kur. */
void install_shell_signals(int interactive);

/* Shell'in dokundugu sinyaller icin SIG_DFL'yi geri getir - cocukta execvp'den
 * once cagir ki cocuk Ctrl-C/Ctrl-Z'ye normal tepki versin. */
void install_child_signals(void);

#endif /* MSH_SIGNALS_H */
