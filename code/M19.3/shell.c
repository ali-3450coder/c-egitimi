/* shell.c — is-kontrolu baslatmali msh REPL'i (M19.3b, M19.3a'yi genisletir).
 *
 * Baslangicta etkilesimli bir shell: (1) on-planda olana kadar bekler, (2)
 * is-kontrol sinyallerini yok sayar, (3) kendini kendi surec grubuna koyar ve
 * terminali kapar. BATCH modda (stdin bir tty degil) o kurulum atlanir -
 * background/jobs/fg/bg yine calisir; yalnizca terminal devri uygulanamaz.
 * Biten arka plan isleri prompt'ta bir SIGCHLD bayragi ile toplanir ve raporlanir
 * (M13.2). M19.3b Bolum 5. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include "parser.h"
#include "exec.h"
#include "jobs.h"
#include "signals.h"
#include "arena.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>

#define MSH_LINE_CAP  4096
#define MSH_ARENA_CAP (64 * 1024)

/* Durumu degisen her cocugu topla, is tablosunu guncelle, sonra biten arka plan
 * islerini raporla ve kaldir. Prompt'ta cagrilir. */
static void reap_jobs(void)
{
    int   st;
    pid_t r;
    while ((r = waitpid(-1, &st, WNOHANG | WUNTRACED | WCONTINUED)) > 0) {
        job_update(r, st);
    }
    jobs_reap_report();
    g_sigchld_flag = 0;
}

static void init_shell(int *interactive_out)
{
    int terminal   = STDIN_FILENO;
    int interactive = isatty(terminal);

    if (interactive) {
        /* Devam etmeden once on-plan surec grubunda olana kadar bekle. */
        while (tcgetpgrp(terminal) != getpgrp()) {
            kill(-getpgrp(), SIGTTIN);
        }
        install_shell_signals(1);
        /* Kendimizi kendi grubumuza koy ve terminali al. */
        pid_t shell_pgid = getpid();
        if (setpgid(shell_pgid, shell_pgid) < 0 && errno != EPERM) {
            perror("setpgid");
        }
        tcsetpgrp(terminal, shell_pgid);
    } else {
        install_shell_signals(0);         /* batch: yalnizca SIGCHLD */
    }

    jobs_init();
    exec_init(terminal, interactive);
    *interactive_out = interactive;
}

int main(void)
{
    static unsigned char backing[MSH_ARENA_CAP];
    struct arena a;
    arena_init(&a, backing, sizeof backing);

    int interactive;
    init_shell(&interactive);

    char line[MSH_LINE_CAP];
    int  last_code = 0;

    for (;;) {
        reap_jobs();

        if (interactive) {
            printf("msh> ");
            fflush(stdout);
        }

        if (fgets(line, sizeof line, stdin) == NULL) {
            if (ferror(stdin) && errno == EINTR) { clearerr(stdin); continue; }
            break;                        /* EOF */
        }

        size_t n = strlen(line);
        if (n > 0 && line[n - 1] == '\n') {
            line[n - 1] = '\0';
        } else {
            int ch = fgetc(stdin);
            if (ch != EOF && ch != '\n') {
                /* Satir MSH_LINE_CAP sinirini asti: kalanini at ve reddet. */
                while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {}
                fprintf(stderr, "msh: command line too long\n");
                last_code = 2;
                continue;
            }
            /* ch == EOF ise son satir '\n' olmadan tam sigdi; ch == '\n' ise tam sinir. */
        }

        arena_reset(&a);
        struct pipeline pl;
        if (parse_line(line, &pl, &a) != 0) { last_code = 2; continue; }
        if (pl.ncmds == 0) { continue; }

        int should_exit = 0;
        int code = 0;
        last_code = exec_pipeline(&pl, line, &should_exit, &code);
        if (should_exit) { return code; }
    }
    return last_code;
}
